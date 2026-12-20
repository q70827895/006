#include "ReportGenerator.h"
#include <fstream>
#include <iostream>
#include <iomanip>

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
