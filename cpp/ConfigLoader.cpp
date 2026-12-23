#include "ConfigLoader.h"
#include "Sensor.h"
#include "SensorFactory.h"
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace
{
/// Один разобранный (но ещё не созданный) датчик из строки конфигурации.
struct ParsedSensor
{
    std::string name;            ///< Название параметра
    std::string unit;            ///< Единица измерения
    SensorThresholds thresholds; ///< Четыре порога
};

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

/// Разобрать число целиком (лишние символы после числа считаются ошибкой).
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

/// Разобрать порог, где «-» или пустое поле означает отсутствующую границу.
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

/// Порядок порогов должен быть неубывающим: низ.авария <= низ.предупр <= верх.предупр <= верх.авария.
bool thresholdsAreOrdered(const SensorThresholds& t)
{
    return !(t.lowAlarm > t.lowWarning ||
             t.lowWarning > t.highWarning ||
             t.highWarning > t.highAlarm);
}

/// Старый формат: «Название,НижнийПорог,ВерхнийПорог».
bool parseThreeColumn(const std::vector<std::string>& parts, ParsedSensor& out)
{
    double low = 0.0;
    double high = 0.0;
    if (!parseNumber(parts[1], low) || !parseNumber(parts[2], high))
        return false;

    out.name = parts[0];
    out.unit = SensorFactory::defaultUnitFor(out.name);
    out.thresholds = SensorThresholds{low, low, high, high};
    return true;
}

/// Новый формат: «Название,Единица,НижнАвария,НижнПредупр,ВерхнПредупр,ВерхнАвария».
bool parseSixColumn(const std::vector<std::string>& parts, ParsedSensor& out)
{
    out.name = parts[0];
    out.unit = parts[1];
    if (out.unit == "-")
        out.unit.clear();
    if (out.unit.empty())
        out.unit = SensorFactory::defaultUnitFor(out.name);

    return parseMissingAware(parts[2], true, out.thresholds.lowAlarm) &&
           parseMissingAware(parts[3], true, out.thresholds.lowWarning) &&
           parseMissingAware(parts[4], false, out.thresholds.highWarning) &&
           parseMissingAware(parts[5], false, out.thresholds.highAlarm);
}

/// Разобрать одну содержательную строку конфигурации.
bool parseSensorLine(const std::string& line, ParsedSensor& out)
{
    const std::vector<std::string> parts = splitCsv(line);

    if (parts.size() == 3)
        return parseThreeColumn(parts, out);
    if (parts.size() == 6)
        return parseSixColumn(parts, out);

    return false; // неподдерживаемое число колонок
}

/// Убрать UTF-8 BOM в начале файла конфигурации.
void stripBom(std::string& line)
{
    if (line.size() >= 3 &&
        static_cast<unsigned char>(line[0]) == 0xEF &&
        static_cast<unsigned char>(line[1]) == 0xBB &&
        static_cast<unsigned char>(line[2]) == 0xBF)
    {
        line.erase(0, 3);
    }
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
            stripBom(line);
            firstLine = false;
        }

        trim(line);
        if (line.empty() || line[0] == '#')
            continue;

        ParsedSensor parsed{};
        if (!parseSensorLine(line, parsed))
            continue;
        if (!thresholdsAreOrdered(parsed.thresholds))
            continue;

        if (Sensor* sensor = SensorFactory::create(parsed.name, parsed.thresholds, parsed.unit))
            sensorList.push_back(sensor);
    }

    return true; // файл открыт; отдельные ошибочные строки просто пропущены
}
