#include <gtest/gtest.h>
#include "ConfigLoader.h"
#include "Sensor.h"
#include "TempSensor.h"
#include "PressureSensor.h"
#include "FlowSensor.h"
#include "VibrationSensor.h"
#include "DewPointSensor.h"
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

class ConfigLoaderTest : public ::testing::Test
{
protected:
    fs::path cfgPath;

    void SetUp() override
    {
        cfgPath = fs::temp_directory_path() / "compressor_test_config.txt";
        fs::remove(cfgPath);
    }

    void TearDown() override
    {
        fs::remove(cfgPath);
    }

    void writeConfig(const std::string& text)
    {
        std::ofstream f(cfgPath);
        f << text;
    }
};

TEST_F(ConfigLoaderTest, LoadsAllSensorTypesWithThresholds)
{
    writeConfig(
        "Температура,0,100\n"
        "Давление,0.5,0.9\n"
        "Расход,0,50\n"
        "Вибрация,0,7.1\n"
        "Точка росы,-20,10\n");

    ConfigLoader loader;
    std::vector<Sensor*> list;
    ASSERT_TRUE(loader.loadFromFile(cfgPath.string(), list));
    ASSERT_EQ(list.size(), 5u);

    EXPECT_NE(dynamic_cast<TempSensor*>(list[0]), nullptr);
    EXPECT_NE(dynamic_cast<PressureSensor*>(list[1]), nullptr);
    EXPECT_NE(dynamic_cast<FlowSensor*>(list[2]), nullptr);
    EXPECT_NE(dynamic_cast<VibrationSensor*>(list[3]), nullptr);
    EXPECT_NE(dynamic_cast<DewPointSensor*>(list[4]), nullptr);

    EXPECT_EQ(list[0]->getName(), "Температура");
    EXPECT_EQ(list[1]->getName(), "Давление");
    EXPECT_EQ(list[4]->getName(), "Точка росы");

    EXPECT_DOUBLE_EQ(list[1]->getLower(), 0.5);
    EXPECT_DOUBLE_EQ(list[1]->getUpper(), 0.9);
    EXPECT_DOUBLE_EQ(list[3]->getUpper(), 7.1);
    EXPECT_DOUBLE_EQ(list[4]->getLower(), -20.0);
    EXPECT_DOUBLE_EQ(list[4]->getUpper(), 10.0);

    for (Sensor* s : list)
        delete s;
}

TEST_F(ConfigLoaderTest, UnknownSensorNameIsSkipped)
{
    writeConfig(
        "Неизвестный датчик,0,10\n"
        "Температура,0,100\n");

    ConfigLoader loader;
    std::vector<Sensor*> list;
    ASSERT_TRUE(loader.loadFromFile(cfgPath.string(), list));
    ASSERT_EQ(list.size(), 1u);
    EXPECT_NE(dynamic_cast<TempSensor*>(list[0]), nullptr);

    for (Sensor* s : list)
        delete s;
}

TEST_F(ConfigLoaderTest, MalformedLineIsSkipped)
{
    writeConfig(
        "Температура,0\n"
        "Давление,0.5,0.9\n");

    ConfigLoader loader;
    std::vector<Sensor*> list;
    ASSERT_TRUE(loader.loadFromFile(cfgPath.string(), list));
    ASSERT_EQ(list.size(), 1u);
    EXPECT_NE(dynamic_cast<PressureSensor*>(list[0]), nullptr);
    EXPECT_DOUBLE_EQ(list[0]->getLower(), 0.5);
    EXPECT_DOUBLE_EQ(list[0]->getUpper(), 0.9);

    for (Sensor* s : list)
        delete s;
}

TEST_F(ConfigLoaderTest, MissingFileReturnsFalse)
{
    ConfigLoader loader;
    std::vector<Sensor*> list;
    EXPECT_FALSE(loader.loadFromFile("no_such_config_98765.txt", list));
    EXPECT_TRUE(list.empty());
}