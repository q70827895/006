#include <gtest/gtest.h>
#include "StatCalculator.h"

TEST(StatCalculatorTest, EmptyHistoryReturnsZeros)
{
    StatCalculator calc;
    StatResult res = calc.calculate({});
    EXPECT_DOUBLE_EQ(res.minVal, 0.0);
    EXPECT_DOUBLE_EQ(res.maxVal, 0.0);
    EXPECT_DOUBLE_EQ(res.avgVal, 0.0);
}

TEST(StatCalculatorTest, SingleValue)
{
    StatCalculator calc;
    StatResult res = calc.calculate({7.5});
    EXPECT_DOUBLE_EQ(res.minVal, 7.5);
    EXPECT_DOUBLE_EQ(res.maxVal, 7.5);
    EXPECT_DOUBLE_EQ(res.avgVal, 7.5);
}

TEST(StatCalculatorTest, MinMaxAndAverage)
{
    StatCalculator calc;
    StatResult res = calc.calculate({10.0, 20.0, 30.0, 40.0});
    EXPECT_DOUBLE_EQ(res.minVal, 10.0);
    EXPECT_DOUBLE_EQ(res.maxVal, 40.0);
    EXPECT_DOUBLE_EQ(res.avgVal, 25.0);
}

TEST(StatCalculatorTest, HandlesNegativeValuesAndDoesNotModifyInput)
{
    StatCalculator calc;
    std::vector<double> data = {-5.0, 5.0, 15.0};
    StatResult res = calc.calculate(data);
    EXPECT_DOUBLE_EQ(res.minVal, -5.0);
    EXPECT_DOUBLE_EQ(res.maxVal, 15.0);
    EXPECT_DOUBLE_EQ(res.avgVal, 5.0);
    EXPECT_EQ(data.size(), 3u);
}

TEST(StatCalculatorTest, DerivedIndicatorsOverWholeHistoryAndInterval)
{
    std::vector<MeasurementRecord> records = {
        {"Расход", "м³/мин", 10.0, 100},
        {"Давление", "МПа", 0.7, 100},
        {"Расход", "м³/мин", 20.0, 200},
        {"Давление", "МПа", 0.7, 200},
        {"Расход", "м³/мин", 30.0, 300},
        {"Давление", "МПа", 0.7, 300},
        {"Расход", "м³/мин", 100.0, 400},
    };

    StatCalculator calc;
    DerivedStatResult all = calc.calculateDerived(records, 2.0, 60.0);
    EXPECT_EQ(all.sampleCount, 7);
    EXPECT_EQ(all.flowSampleCount, 4);
    EXPECT_EQ(all.cycleCount, 4);
    EXPECT_DOUBLE_EQ(all.averageFlow, 40.0);
    EXPECT_DOUBLE_EQ(all.runtimeHours, 8.0 / 60.0);
    EXPECT_DOUBLE_EQ(all.integralFlow, 320.0);
    EXPECT_DOUBLE_EQ(all.energyKwh, 8.0);
    EXPECT_DOUBLE_EQ(all.energyIntensity, 0.025);

    // Интервал [150, 350] включает записи с метками 200 и 300.
    DerivedStatResult part = calc.calculateDerived(records, 150, 350, 2.0, 60.0);
    EXPECT_EQ(part.sampleCount, 4);
    EXPECT_EQ(part.cycleCount, 2);
    EXPECT_DOUBLE_EQ(part.averageFlow, 25.0);
    EXPECT_DOUBLE_EQ(part.integralFlow, 100.0);
    EXPECT_DOUBLE_EQ(part.energyKwh, 4.0);
    EXPECT_DOUBLE_EQ(part.energyIntensity, 0.04);
}