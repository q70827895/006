#include "ReportGenerator.h"
#include "TimeUtil.h"
#include <fstream>
#include <iomanip>
#include <iostream>

namespace
{
/// Записать в отчёт период измерений в человекочитаемом виде.
void writePeriod(std::ofstream& out, std::time_t from, std::time_t to)
{
    out << "Период: ";
    if (from > 0)
        out << "с " << timeutil::formatTimestamp(from);
    else
        out << "с начала истории";

    if (to > 0)
        out << " по " << timeutil::formatTimestamp(to);
    else
        out << " (без верхней границы)";
    out << "\n";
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

    const StatResult st = StatCalculator().calculate(history);

    out << "==== ОТЧЁТ ПО ДАННЫМ ДАТЧИКОВ ====\n";
    out << std::fixed << std::setprecision(2);
    out << "Минимум: " << st.minVal << "\n";
    out << "Максимум: " << st.maxVal << "\n";
    out << "Среднее значение: " << st.avgVal << "\n";
    out << "Количество измерений: " << history.size() << "\n";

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

    const DerivedStatResult st = StatCalculator().calculateDerived(
        measurements, from, to, intervalMinutes, compressorPowerKw);

    out << "==== ОТЧЁТ ПО КОМПРЕССОРНОЙ СТАНЦИИ ====\n";
    out << std::fixed << std::setprecision(2);

    if (from > 0 || to > 0)
        writePeriod(out, from, to);
    else
        out << "Период: вся история\n";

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
        size_t number = 1;
        for (const std::string& event : events)
            out << number++ << ". " << event << "\n";
    }

    std::cout << "Отчёт сохранён в " << outPath << "\n";
    return true;
}
