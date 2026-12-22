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