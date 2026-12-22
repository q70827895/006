/**
 * @file ReportGenerator.h
 * @brief Формирование текстового отчёта по результатам измерений.
 */
#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <ctime>
#include <string>
#include <vector>
#include "StatCalculator.h"

/**
 * @brief Генератор отчёта по данным мониторинга компрессорной станции.
 */
class ReportGenerator
{
public:
    /**
     * @brief Упрощённый отчёт только по массиву чисел (совместимость).
     * @param history История значений
     * @param outPath Путь к выходному файлу
     * @return true при успешной записи
     */
    bool makeReport(const std::vector<double>& history, const std::string& outPath);

    /**
     * @brief Полный отчёт: статистика, производные показатели и события.
     * @param measurements Структурированные измерения
     * @param events События монитора (предупреждения, аварии, этапы проверки)
     * @param outPath Путь к выходному файлу
     * @param intervalMinutes Шаг дискретизации, мин
     * @param compressorPowerKw Установленная мощность, кВт
     * @param from Начало периода (0 — без ограничения)
     * @param to Конец периода (0 — без ограничения)
     * @return true при успешной записи
     */
    bool makeReport(const std::vector<MeasurementRecord>& measurements,
                    const std::vector<std::string>& events,
                    const std::string& outPath,
                    double intervalMinutes = 1.0,
                    double compressorPowerKw = 75.0,
                    std::time_t from = 0,
                    std::time_t to = 0);
};

#endif