#include <gtest/gtest.h>
#include "Monitor.h"
#include "Sensor.h"
#include "Observer.h"
#include "Subscriber.h"
#include "DataProvider.h"
#include "TempSensor.h"
#include "PressureSensor.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace
{
class RecordingObserver : public Observer
{
public:
    std::vector<Sensor*> alarms;
    std::vector<Sensor*> warnings;
    void onAlarm(Sensor* s) override { alarms.push_back(s); }
    void onWarning(Sensor* s) override { warnings.push_back(s); }
};

class RecordingSubscriber : public Subscriber
{
public:
    std::vector<std::string> messages;
    void update(const std::string& m) override { messages.push_back(m); }

    bool contains(const std::string& part) const
    {
        return std::any_of(messages.begin(), messages.end(),
            [&](const std::string& m) { return m.find(part) != std::string::npos; });
    }
};
} // namespace

class MonitorTest : public ::testing::Test
{
protected:
    Monitor monitor;
    RecordingObserver observer;
    RecordingSubscriber subscriber;
    DataProvider* dp = nullptr;
    fs::path journalPath;

    void SetUp() override
    {
        dp = DataProvider::getInstance();
        dp->clearHistory();
        dp->setSource(DataSource::MANUAL);
        monitor.addObserver(&observer);
        monitor.addEventSubscriber(&subscriber);
        journalPath = fs::temp_directory_path() / "compressor_test_monitor_journal.txt";
        fs::remove(journalPath);
    }

    void TearDown() override
    {
        dp->setSource(DataSource::MANUAL);
        dp->closeLogFile();
        dp->clearHistory();
        fs::remove(journalPath);
    }

    void writeJournal(const std::string& text)
    {
        std::ofstream f(journalPath);
        f << text;
    }
};

TEST_F(MonitorTest, AddGetAndClearSensors)
{
    TempSensor a("Температура", 0.0, 100.0);
    TempSensor b("Ещё датчик", 0.0, 100.0);

    monitor.addSensor(&a);
    monitor.addSensor(&b);

    EXPECT_EQ(monitor.getSensorCount(), 2);
    EXPECT_EQ(monitor.getSensorByIndex(0), &a);
    EXPECT_EQ(monitor.getSensorByIndex(1), &b);
    EXPECT_EQ(monitor.getSensorByIndex(-1), nullptr);
    EXPECT_EQ(monitor.getSensorByIndex(2), nullptr);

    // Датчик с уже зарегистрированным именем повторно не добавляется.
    TempSensor duplicate("Температура", 0.0, 100.0);
    monitor.addSensor(&duplicate);
    EXPECT_EQ(monitor.getSensorCount(), 2);
    EXPECT_EQ(monitor.getSensorByIndex(0), &a); // прежний указатель сохранён

    // clearSensors() очищает список, не удаляя сами объекты (они не принадлежат монитору).
    monitor.clearSensors();
    EXPECT_EQ(monitor.getSensorCount(), 0);
    EXPECT_EQ(monitor.getSensorByIndex(0), nullptr);
}

TEST_F(MonitorTest, CheckWithoutSensorsDoesNothing)
{
    monitor.checkAllSensor();
    EXPECT_TRUE(subscriber.messages.empty());
    EXPECT_TRUE(observer.alarms.empty());
}

TEST_F(MonitorTest, ManualModeChecksSensorValueAndLogsNormal)
{
    TempSensor s("Температура", 0.0, 100.0);
    s.setTestValue(50.0);
    monitor.addSensor(&s);

    monitor.checkAllSensor();

    EXPECT_DOUBLE_EQ(s.getValue(), 50.0); // в ручном режиме значение не подменяется
    EXPECT_TRUE(observer.alarms.empty());
    EXPECT_TRUE(subscriber.contains("Температура"));
    EXPECT_TRUE(subscriber.contains("50"));
    EXPECT_TRUE(subscriber.contains("НОРМА"));
}

TEST_F(MonitorTest, ManualModeAlarmNotifiesObserver)
{
    TempSensor s("Температура", 0.0, 100.0);
    s.setTestValue(150.0);
    monitor.addSensor(&s);

    monitor.checkAllSensor();

    ASSERT_EQ(observer.alarms.size(), 1u);
    EXPECT_EQ(observer.alarms[0], &s);
    EXPECT_TRUE(subscriber.contains("АВАРИЯ"));
}

TEST_F(MonitorTest, SimulationModeTakesValuesFromProvider)
{
    dp->setSource(DataSource::SIMULATION);

    TempSensor a("Температура", 0.0, 100.0);
    PressureSensor b("Давление", 0.5, 0.9);
    monitor.addSensor(&a);
    monitor.addSensor(&b);

    monitor.checkAllSensor();

    // Два датчика -> два значения в истории DataProvider
    EXPECT_EQ(dp->getHistory().size(), 2u);
    const auto ra = a.nominalRange();
    EXPECT_GE(a.getValue(), ra.first);
    EXPECT_LE(a.getValue(), ra.second);
    const auto rb = b.nominalRange();
    EXPECT_GE(b.getValue(), rb.first);
    EXPECT_LE(b.getValue(), rb.second);

    // начало проверки + 2 датчика + конец
    EXPECT_EQ(subscriber.messages.size(), 4u);
    EXPECT_TRUE(subscriber.contains("симуляция"));
}

TEST_F(MonitorTest, LogFileModeTakesValuesFromJournalAndStopsWhenExhausted)
{
    writeJournal("12.5\n85\n3\n");
    dp->setSource(DataSource::LOG_FILE);
    ASSERT_TRUE(dp->openLogFile(journalPath.string()));

    TempSensor a("Температура", 0.0, 100.0);
    TempSensor b("Давление", 0.0, 100.0);
    monitor.addSensor(&a);
    monitor.addSensor(&b);

    // Первая проверка: читаются первые два значения
    monitor.checkAllSensor();
    EXPECT_DOUBLE_EQ(a.getValue(), 12.5);
    EXPECT_DOUBLE_EQ(b.getValue(), 85.0);
    EXPECT_TRUE(observer.alarms.empty());

    // Вторая проверка: третье значение достаётся a, для b журнал закончился
    monitor.checkAllSensor();
    EXPECT_DOUBLE_EQ(a.getValue(), 3.0);
    EXPECT_DOUBLE_EQ(b.getValue(), 85.0); // осталось прежним
    EXPECT_TRUE(subscriber.contains("остановлена"));
    EXPECT_EQ(dp->getHistory().size(), 3u);
}

TEST_F(MonitorTest, LogFileModeAlarmTriggersObserver)
{
    writeJournal("150\n50\n");
    dp->setSource(DataSource::LOG_FILE);
    ASSERT_TRUE(dp->openLogFile(journalPath.string()));

    TempSensor a("Температура", 0.0, 100.0);
    TempSensor b("Давление", 0.0, 100.0);
    monitor.addSensor(&a);
    monitor.addSensor(&b);

    monitor.checkAllSensor();

    ASSERT_EQ(observer.alarms.size(), 1u);
    EXPECT_EQ(observer.alarms[0], &a);
    EXPECT_TRUE(subscriber.contains("АВАРИЯ"));
}

TEST_F(MonitorTest, WarningStateNotifiesObserverAndLogsWarning)
{
    TempSensor s("Температура", 0.0, 0.0, 90.0, 110.0, "°C");
    s.setTestValue(95.0);
    monitor.addSensor(&s);

    monitor.checkAllSensor();

    EXPECT_TRUE(observer.alarms.empty());
    ASSERT_EQ(observer.warnings.size(), 1u);
    EXPECT_EQ(observer.warnings[0], &s);
    EXPECT_TRUE(subscriber.contains("ПРЕДУПРЕЖДЕНИЕ"));
    EXPECT_EQ(s.evaluateState(), AlarmLevel::WARNING);

    s.setTestValue(120.0);
    monitor.checkAllSensor();
    EXPECT_EQ(observer.alarms.size(), 1u);
    EXPECT_TRUE(subscriber.contains("АВАРИЯ"));
    EXPECT_FALSE(monitor.getEvents().empty());
}

TEST_F(MonitorTest, SimulationStoresStructuredMeasurementsWithUnits)
{
    dp->setSource(DataSource::SIMULATION);

    TempSensor t("Температура", 0.0, 0.0, 90.0, 110.0, "°C");
    PressureSensor p("Давление", 0.5, 0.6, 0.8, 0.9, "МПа");
    monitor.addSensor(&t);
    monitor.addSensor(&p);

    monitor.checkAllSensor();

    ASSERT_EQ(dp->getMeasurements().size(), 2u);
    EXPECT_EQ(dp->getMeasurements()[0].sensorName, "Температура");
    EXPECT_EQ(dp->getMeasurements()[0].unit, "°C");
    EXPECT_EQ(dp->getMeasurements()[1].sensorName, "Давление");
    EXPECT_EQ(dp->getMeasurements()[1].unit, "МПа");
    EXPECT_GT(dp->getMeasurements()[0].timestamp, 0);
}