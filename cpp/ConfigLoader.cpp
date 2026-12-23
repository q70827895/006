#include "ConfigLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <limits>
#include <vector>
#include "SensorFactory.h"
#include "Sensor.h"

namespace
{
void trim(std::string& str)
{
    const size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos)
    {
        str.clear();
        return;
    }
    const size_t end = str.find_last_not_of(" \t\r\n");
    str = str.substr(start, end - start + 1);
}

std::vector<std::string> splitCsv(const std::string& line)
{
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ','))
    {
        trim(item);
        parts.push_back(item);
    }
    return parts;
}

bool parseNumber(const std::string& text, double& out)
{
    if (text.empty())
        return false;
    try
    {
        size_t pos = 0;
        const double value = std::stod(text, &pos);
        if (pos != text.size())
            return false;
        out = value;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool parseMissingAware(const std::string& text, bool isLower, double& out)
{
    if (text.empty() || text == "-")
    {
        out = isLower ? -std::numeric_limits<double>::infinity()
                      : std::numeric_limits<double>::infinity();
        return true;
    }
    return parseNumber(text, out);
}
} // namespace

bool ConfigLoader::loadFromFile(const std::string& filePath, std::vector<Sensor*>& sensorList)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        std::cout << "Ошибка: не удалось открыть файл конфигурации\n";
        return false;
    }

    bool firstLine = true;
    std::string line;
    while (std::getline(file, line))
    {
        if (firstLine)
        {
            // Убираем UTF-8 BOM, если файл сохранён с ним.
            if (line.size() >= 3 &&
                static_cast<unsigned char>(line[0]) == 0xEF &&
                static_cast<unsigned char>(line[1]) == 0xBB &&
                static_cast<unsigned char>(line[2]) == 0xBF)
            {
                line.erase(0, 3);
            }
            firstLine = false;
        }

        trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        std::vector<std::string> parts = splitCsv(line);
        if (parts.size() != 3 && parts.size() != 6)
            continue;

        const std::string& name = parts[0];
        SensorThresholds thresholds{};
        std::string unit;

        if (parts.size() == 3)
        {
            // Совместимость со старым форматом: имя,下限,上限.
            double low = 0.0, high = 0.0;
            if (!parseNumber(parts[1], low) || !parseNumber(parts[2], high))
                continue;
            thresholds = SensorThresholds{low, low, high, high};
            unit = SensorFactory::defaultUnitFor(name);
        }
        else
        {
            // Новый формат: имя,единица,нижнАвария,нижнПредупр,верхнПредупр,верхнАвария.
            unit = parts[1];
            if (unit == "-")
                unit.clear();
            if (unit.empty())
                unit = SensorFactory::defaultUnitFor(name);

            if (!parseMissingAware(parts[2], true, thresholds.lowAlarm) ||
                !parseMissingAware(parts[3], true, thresholds.lowWarning) ||
                !parseMissingAware(parts[4], false, thresholds.highWarning) ||
                !parseMissingAware(parts[5], false, thresholds.highAlarm))
            {
                continue;
            }
        }

        if (thresholds.lowAlarm > thresholds.lowWarning ||
            thresholds.lowWarning > thresholds.highWarning ||
            thresholds.highWarning > thresholds.highAlarm)
        {
            continue;
        }

        Sensor* sensor = SensorFactory::create(name, thresholds, unit);
        if (sensor)
            sensorList.push_back(sensor);
    }

    file.close();
    return true;
}