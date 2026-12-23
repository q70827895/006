/**
 * @file TimeUtil.h
 * @brief Единая функция форматирования отметок времени.
 *
 * Раньше одинаковый код с localtime_s/localtime и std::put_time дублировался
 * в Logger.cpp и ReportGenerator.cpp. Теперь форматирование собрано в одном
 * месте, а различия платформ Windows/POSIX скрыты внутри функции.
 */
#ifndef TIMEUTIL_H
#define TIMEUTIL_H

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

namespace timeutil
{
/**
 * @brief Преобразовать время в локальную структуру std::tm.
 * @param t Момент времени
 * @return Локальное время в виде std::tm
 */
inline std::tm toLocalTime(std::time_t t)
{
    std::tm buffer{};
#ifdef _WIN32
    localtime_s(&buffer, &t);
#else
    buffer = *std::localtime(&t);
#endif
    return buffer;
}

/**
 * @brief Отформатировать время как «ГГГГ-ММ-ДД ЧЧ:ММ:СС».
 * @param t Момент времени; для t <= 0 возвращается «не задано»
 * @return Строка с отметкой времени
 */
inline std::string formatTimestamp(std::time_t t)
{
    if (t <= 0)
        return "не задано";

    const std::tm buffer = toLocalTime(t);
    std::ostringstream oss;
    oss << std::put_time(&buffer, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}
} // namespace timeutil

#endif
