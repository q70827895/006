#include <gtest/gtest.h>
#include "DataProvider.h"
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

class DataProviderTest : public ::testing::Test
{
protected:
    DataProvider* dp = nullptr;
    fs::path journalPath;

    void SetUp() override
    {
        dp = DataProvider::getInstance();
        dp->clearHistory();
        dp->setSource(DataSource::MANUAL);
        journalPath = fs::temp_directory_path() / "compressor_test_journal.txt";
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

TEST_F(DataProviderTest, SingletonReturnsSameInstance)
{
    EXPECT_EQ(DataProvider::getInstance(), dp);
    EXPECT_NE(dp, nullptr);
}

TEST_F(DataProviderTest, SimulationProducesValuesInRangeAndStoresHistory)
{
    dp->setSource(DataSource::SIMULATION);

    for (int i = 0; i < 100; ++i)
    {
        double v = -1.0;
        ASSERT_TRUE(dp->tryGetNextValue(v));
        EXPECT_GE(v, 0.0);
        EXPECT_LT(v, 100.0);
    }

    EXPECT_EQ(dp->getHistory().size(), 100u);
}

TEST_F(DataProviderTest, ManualModeDoesNotProduceAutomaticValues)
{
    double v = 123.0;
    EXPECT_FALSE(dp->tryGetNextValue(v));
    EXPECT_DOUBLE_EQ(v, 123.0); // значение не тронуто
    EXPECT_TRUE(dp->getHistory().empty());
}

TEST_F(DataProviderTest, AddManualValueStoresInHistory)
{
    dp->addManualValue(5.5);
    dp->addManualValue(-2.0);

    ASSERT_EQ(dp->getHistory().size(), 2u);
    EXPECT_DOUBLE_EQ(dp->getHistory()[0], 5.5);
    EXPECT_DOUBLE_EQ(dp->getHistory()[1], -2.0);
}

TEST_F(DataProviderTest, ClearHistoryEmptiesHistory)
{
    dp->addManualValue(1.0);
    ASSERT_FALSE(dp->getHistory().empty());
    dp->clearHistory();
    EXPECT_TRUE(dp->getHistory().empty());
}

TEST_F(DataProviderTest, LogFileSourceReadsValuesSequentially)
{
    writeJournal("10.5\n20\n-3.25\n");

    dp->setSource(DataSource::LOG_FILE);
    ASSERT_TRUE(dp->openLogFile(journalPath.string()));

    double v = 0.0;
    ASSERT_TRUE(dp->tryGetNextValue(v));
    EXPECT_DOUBLE_EQ(v, 10.5);
    ASSERT_TRUE(dp->tryGetNextValue(v));
    EXPECT_DOUBLE_EQ(v, 20.0);
    ASSERT_TRUE(dp->tryGetNextValue(v));
    EXPECT_DOUBLE_EQ(v, -3.25);

    // Журнал закончился
    EXPECT_FALSE(dp->tryGetNextValue(v));
    EXPECT_DOUBLE_EQ(dp->getNextValue(), -1.0);

    // Только реально прочитанные значения попадают в историю
    EXPECT_EQ(dp->getHistory().size(), 3u);
}

TEST_F(DataProviderTest, LogFileWithoutOpenReturnsFalse)
{
    dp->setSource(DataSource::LOG_FILE);
    double v = 0.0;
    EXPECT_FALSE(dp->tryGetNextValue(v));
}

TEST_F(DataProviderTest, OpenMissingLogFileReturnsFalse)
{
    EXPECT_FALSE(dp->openLogFile("no_such_journal_98765.txt"));
}

TEST_F(DataProviderTest, SwitchingSourceChangesMode)
{
    dp->setSource(DataSource::SIMULATION);
    EXPECT_EQ(dp->getSource(), DataSource::SIMULATION);

    dp->setSource(DataSource::LOG_FILE);
    EXPECT_EQ(dp->getSource(), DataSource::LOG_FILE);

    // Старый метод setSimMode тоже должен менять источник
    dp->setSimMode(true);
    EXPECT_EQ(dp->getSource(), DataSource::SIMULATION);
    dp->setSimMode(false);
    EXPECT_EQ(dp->getSource(), DataSource::LOG_FILE);
}

TEST_F(DataProviderTest, ManualMeasurementStoresNameUnitAndTimestamp)
{
    dp->addManualMeasurement(12.5, "Расход", "м³/мин");

    ASSERT_EQ(dp->getHistory().size(), 1u);
    EXPECT_DOUBLE_EQ(dp->getHistory()[0], 12.5);
    ASSERT_EQ(dp->getMeasurements().size(), 1u);
    EXPECT_EQ(dp->getMeasurements()[0].sensorName, "Расход");
    EXPECT_EQ(dp->getMeasurements()[0].unit, "м³/мин");
    EXPECT_DOUBLE_EQ(dp->getMeasurements()[0].value, 12.5);
    EXPECT_GT(dp->getMeasurements()[0].timestamp, 0);

    const std::time_t future = dp->getMeasurements()[0].timestamp + 1000;
    EXPECT_TRUE(dp->getMeasurementsSince(future).empty());
    EXPECT_EQ(dp->getMeasurementsSince(0).size(), 1u);
}