#include <gtest/gtest.h>
#include "Sensor.h"
#include "TempSensor.h"
#include "PressureSensor.h"
#include "FlowSensor.h"
#include "VibrationSensor.h"
#include "DewPointSensor.h"
#include "SensorFactory.h"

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

TEST(SensorTest, FourThresholdsProduceThreeStates)
{
    PressureSensor p("Давление", 0.5, 0.6, 0.8, 0.9, "МПа");
    EXPECT_EQ(p.getUnit(), "МПа");
    EXPECT_DOUBLE_EQ(p.getLowerAlarm(), 0.5);
    EXPECT_DOUBLE_EQ(p.getLowerWarning(), 0.6);
    EXPECT_DOUBLE_EQ(p.getUpperWarning(), 0.8);
    EXPECT_DOUBLE_EQ(p.getUpperAlarm(), 0.9);

    p.setTestValue(0.7);
    EXPECT_EQ(p.evaluateState(), AlarmLevel::NORMAL);
    EXPECT_FALSE(p.isWarning());
    EXPECT_FALSE(p.isOverLimit());

    p.setTestValue(0.55);
    EXPECT_EQ(p.evaluateState(), AlarmLevel::WARNING);
    EXPECT_TRUE(p.isWarning());
    EXPECT_FALSE(p.isOverLimit());
    EXPECT_EQ(p.getState().name(), "ПРЕДУПРЕЖДЕНИЕ");

    p.setTestValue(0.45);
    EXPECT_EQ(p.evaluateState(), AlarmLevel::ALARM);
    EXPECT_TRUE(p.isOverLimit());
    EXPECT_EQ(p.getState().name(), "АВАРИЯ");

    p.setTestValue(0.85);
    EXPECT_EQ(p.evaluateState(), AlarmLevel::WARNING);
    p.setTestValue(0.95);
    EXPECT_EQ(p.evaluateState(), AlarmLevel::ALARM);
}

TEST(SensorFactoryTest, CreatesKnownSensorsAndRejectsUnknown)
{
    SensorThresholds t{0.5, 0.6, 0.8, 0.9};
    Sensor* p = SensorFactory::create("Давление", t, "МПа");
    ASSERT_NE(p, nullptr);
    EXPECT_NE(dynamic_cast<PressureSensor*>(p), nullptr);
    EXPECT_EQ(p->getUnit(), "МПа");
    delete p;

    Sensor* unknown = SensorFactory::create("Неизвестный", t, "");
    EXPECT_EQ(unknown, nullptr);
}