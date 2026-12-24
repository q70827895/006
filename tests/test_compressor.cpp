#include <gtest/gtest.h>
#include "Compressor.h"
#include "Monitor.h"
#include "Subscriber.h"
#include <random>
#include <string>

namespace
{
/// Тестовый подписчик: собирает текстовые события монитора.
class RecordingSubscriber : public Subscriber
{
public:
    std::vector<std::string> messages;
    void update(const std::string& m) override { messages.push_back(m); }

    bool contains(const std::string& part) const
    {
        for (const auto& m : messages)
            if (m.find(part) != std::string::npos)
                return true;
        return false;
    }
};
} // namespace

TEST(CompressorTest, InitialStateIsStopped)
{
    Compressor c("№1", "Компрессор-1");
    EXPECT_EQ(c.state(), CompressorState::STOPPED);
    EXPECT_EQ(c.getId(), "№1");
    EXPECT_EQ(c.getName(), "Компрессор-1");
    EXPECT_EQ(c.stateNameRu(), "ОСТАНОВЛЕН");
    EXPECT_EQ(c.stateNameCn(), "停止");
}

TEST(CompressorTest, SetStateUpdatesNames)
{
    Compressor c("№2", "Компрессор-2");

    c.setState(CompressorState::ALARM);
    EXPECT_EQ(c.state(), CompressorState::ALARM);
    EXPECT_EQ(c.stateNameRu(), "АВАРИЯ");
    EXPECT_EQ(c.stateNameCn(), "报警");

    c.setState(CompressorState::RUNNING);
    EXPECT_EQ(c.stateNameRu(), "РАБОТАЕТ");
    EXPECT_EQ(c.stateNameCn(), "运行");
}

TEST(CompressorTest, SampleProducesValidState)
{
    Compressor c("№1", "Компрессор-1");
    std::mt19937 rng{42};

    // Прогоняем несколько выборок: состояние всегда остаётся валидным перечислением.
    for (int i = 0; i < 50; ++i)
        c.sample(rng);

    EXPECT_TRUE(c.state() == CompressorState::RUNNING ||
                c.state() == CompressorState::ALARM ||
                c.state() == CompressorState::STOPPED);
}

TEST(CompressorTest, MonitorLogsCompressorEvent)
{
    Monitor monitor;
    RecordingSubscriber subscriber;
    monitor.addEventSubscriber(&subscriber);

    Compressor c("№1", "Компрессор-1");
    monitor.addCompressor(&c);
    EXPECT_EQ(monitor.getCompressorCount(), 1);

    monitor.checkCompressors();

    EXPECT_TRUE(subscriber.contains("Компрессор №1"));
    EXPECT_TRUE(subscriber.contains("Компрессор-1"));
}
