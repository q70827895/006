#include "ReportGenerator.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace
{
std::string formatTime(std::time_t t)
{
    if (t <= 0)
        return "не задано";

    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &t);
#else
    tmBuf = *std::localtime(&t);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}
} // namespace

bool ReportGenerator::makeReport(const std::vector<double>& history, const std::string& outPath)
{
    std::ofstream out(outPath);
    if (!out.is_open())
    {
        std::cout << "Ошибка: не удалось создать отчёт\n";
        return false;
    }
    StatCalculator calc;
    StatResult st = calc.calculate(history);

    out << "==== ОТЧЁТ ПО ДАННЫМ ДАТЧИКОВ ====\n";
    out << std::fixed << std::setprecision(2);
    out << "Минимум: " << st.minVal << "\n";
    out << "Максимум: " << st.maxVal << "\n";
    out << "Среднее значение: " << st.avgVal << "\n";
    out << "Количество измерений: " << history.size() << "\n";
    out.close();
    std::cout << "Отчёт сохранён в " << outPath << "\n";
    return true;
}

bool ReportGenerator::makeReport(const std::vector<MeasurementRecord>& measurements,
                                 const std::vector<std::string>& events,
                                 const std::string& outPath,
                                 double intervalMinutes,
                                 double compressorPowerKw,
                                 std::time_t from,
                                 std::time_t to)
{
    std::ofstream out(outPath);
    if (!out.is_open())
    {
        std::cout << "Ошибка: не удалось создать отчёт\n";
        return false;
    }

    StatCalculator calc;
    DerivedStatResult st = calc.calculateDerived(
        measurements, from, to, intervalMinutes, compressorPowerKw);

    out << "==== ОТЧЁТ ПО КОМПРЕССОРНОЙ СТАНЦИИ ====\n";
    out << std::fixed << std::setprecision(2);
    if (from > 0 || to > 0)
    {
        out << "Период: ";
        if (from > 0)
            out << "с " << formatTime(from).c_str();
        else
            out << "с начала истории";
        if (to > 0)
            out << " по " << formatTime(to).c_str();
        else
            out << " (без верхней границы)";
        out << "\n";
    }
    else
    {
        out << "Период: вся история\n";
    }
    out << "Шаг дискретизации: " << st.intervalMinutes << " мин\n";
    out << "Установленная мощность: " << compressorPowerKw << " кВт\n";
    out << "Количество измерений: " << st.sampleCount << "\n";
    out << "Минимум: " << st.minVal << "\n";
    out << "Максимум: " << st.maxVal << "\n";
    out << "Среднее значение: " << st.avgVal << "\n\n";

    out << "==== ПРОИЗВОДНЫЕ ПОКАЗАТЕЛИ ====\n";
    out << "Средняя производительность: " << st.averageFlow << " м³/мин\n";
    out << "Выработка сжатого воздуха (интегральный расход): "
        << st.integralFlow << " м³\n";
    out << "Наработка: " << st.runtimeHours << " ч ("
        << st.cycleCount << " циклов опроса)\n";
    out << "Энергопотребление: " << st.energyKwh << " кВт·ч\n";
    out << "Энергоёмкость: " << st.energyIntensity << " кВт·ч/м³\n\n";

    out << "==== СОБЫТИЯ ПО КОМПРЕССОРУ ====\n";
    if (events.empty())
    {
        out << "События отсутствуют\n";
    }
    else
    {
        for (size_t i = 0; i < events.size(); ++i)
            out << (i + 1) << ". " << events[i] << "\n";
    }

    out.close();
    std::cout << "Отчёт сохранён в " << outPath << "\n";
    return true;
}