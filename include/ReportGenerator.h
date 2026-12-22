/**
 * @file ReportGenerator.h
 * @brief Формирование текстового отчёта по результатам измерений.
 */
#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <vector>
#include <string>
#include "StatCalculator.h"

/**
 * @brief Генератор отчёта: сохраняет статистику по истории измерений в файл.
 */
class ReportGenerator
{
public:
    /**
     * @brief Сформировать и сохранить текстовый отчёт.
     * @param history История измерений
     * @param outPath Путь к выходному файлу (например, "report.txt")
     * @return true при успешной записи, false если файл не удалось открыть
     */
    bool makeReport(const std::vector<double>& history, const std::string& outPath);
};

#endif