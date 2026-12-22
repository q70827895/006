#include <gtest/gtest.h>
#include "Sensor.h"
#include "TempSensor.h"
#include "PressureSensor.h"
#include "FlowSensor.h"
#include "VibrationSensor.h"
#include "DewPointSensor.h"

TEST(SensorTest, DefaultStateAndAccessors)
{
    Sensor s("Тест", 10.0, 80.0);
    EXPECT_EQ(s.getName(), "Тест");
    EXPECT_DOUBLE_EQ(s.getValue(), 0.0);
    EXPECT_DOUBLE_EQ(s.getLower(), 10.0);
    EXPECT_DOUBLE_EQ(s.getUpper(), 80.0);
    EXPECT_DOUBLE_EQ(s.getLowerThreshold(), 10.0);
    EXPECT_DOUBLE_EQ(s.getUpperThreshold(), 80.0);
}

TEST(SensorTest, SetTestValueStoresValue)
{
    Sensor s("Тест", 0.0, 100.0);
    s.setTestValue(42.5);
    EXPECT_DOUBLE_EQ(s.getValue(), 42.5);
}

TEST(SensorTest, ValuesInsideRangeAreNormal)
{
    Sensor s("Тест", 10.0, 80.0);

    s.setTestValue(45.0);
    EXPECT_FALSE(s.isOverLimit());

    // Границы диапазона входят в норму
    s.setTestValue(10.0);
    EXPECT_FALSE(s.isOverLimit());
    s.setTestValue(80.0);
    EXPECT_FALSE(s.isOverLimit());
}

TEST(SensorTest, ValuesOutsideRangeAreAlarm)
{
    Sensor s("Тест", 10.0, 80.0);

    s.setTestValue(9.99);
    EXPECT_TRUE(s.isOverLimit());
    s.setTestValue(80.01);
    EXPECT_TRUE(s.isOverLimit());
    s.setTestValue(-100.0);
    EXPECT_TRUE(s.isOverLimit());
}

TEST(SensorTest, SubclassesUseConfiguredNameAndThresholds)
{
    TempSensor t("Температура", 0.0, 100.0);
    PressureSensor p("Давление", 0.5, 0.9);
    FlowSensor f("Расход", 0.0, 50.0);
    VibrationSensor v("Вибрация", 0.0, 7.1);
    DewPointSensor d("Точка росы", -20.0, 10.0);

    EXPECT_EQ(t.getName(), "Температура");
    EXPECT_EQ(p.getName(), "Давление");
    EXPECT_EQ(f.getName(), "Расход");
    EXPECT_EQ(v.getName(), "Вибрация");
    EXPECT_EQ(d.getName(), "Точка росы");

    EXPECT_DOUBLE_EQ(p.getLower(), 0.5);
    EXPECT_DOUBLE_EQ(p.getUpper(), 0.9);
    EXPECT_DOUBLE_EQ(v.getUpper(), 7.1);

    // Подклассы не должны подменять значение случайными числами
    v.setTestValue(3.5);
    EXPECT_DOUBLE_EQ(v.getValue(), 3.5);
    v.setTestValue(8.0);
    EXPECT_TRUE(v.isOverLimit());
}