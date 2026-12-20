#include "ConfigLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include "TempSensor.h"
#include "PressureSensor.h"
#include "FlowSensor.h"
#include "VibrationSensor.h"
#include "DewPointSensor.h"
#include "Sensor.h"
#include "Monitor.h"

// 内部辅助去空格
static void trim(std::string& str)
{
    size_t start = str.find_first_not_of(" \t");
    size_t end = str.find_last_not_of(" \t");
    if (start == std::string::npos) return;
    str = str.substr(start, end - start + 1);
}

// 版本1：加载到 vector
bool ConfigLoader::loadFromFile(const std::string& filePath, std::vector<Sensor*>& sensorList)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        std::cout << "Ошибка: не удалось открыть файл конфигурации\n";
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::cout << "Прочитана строка: " << line << "\n";
        std::stringstream ss(line);
        std::string name;
        double low, high;
        char comma;

        if (std::getline(ss, name, ',') && (ss >> low >> comma >> high))
        {
            trim(name);
            Sensor* s = nullptr;
            std::cout << "DEBUG: сравниваем name = |" << name << "|\n";

            if (name == "Температура")
            {
                std::cout << "DEBUG: попали в Температура\n";
                s = new TempSensor(name, low, high);
            }
            else if (name == "Давление")
            {
                std::cout << "DEBUG: попали в Давление\n";
                s = new PressureSensor(name, low, high);
            }
            else if (name == "Расход")
            {
                s = new FlowSensor(name,low, high);
            }
            else if (name == "Вибрация")
            {
                s = new VibrationSensor(name,low, high);
            }
            else if (name == "Точка росы")
            {
                s = new DewPointSensor(name,low, high);
            }

            if (s != nullptr)
            {
                sensorList.push_back(s);
                std::cout << "DEBUG: датчик добавлен в vector\n";
            }
            else
            {
                std::cout << "DEBUG: неизвестный тип\n";
            }
        }
        else
        {
            std::cout << "❌ Ошибка разбора строки\n";
        }
    }

    file.close();
    std::cout << "Итого в списке: " << sensorList.size() << " датчиков\n";
    std::cout << "Конфигурация загружена успешно\n";
    return true;
}

