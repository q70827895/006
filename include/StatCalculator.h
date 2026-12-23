/**
 * @file StatCalculator.h
 * @brief Расчёт статистических и производных показателей по измерениям.
 */
#ifndef STATCALCULATOR_H
#define STATCALCULATOR_H

#include <ctime>
#include <vector>
#include "DataProvider.h"

/**
 * @brief Результаты базового расчёта статистики (совместимость).
 */
struct StatResult
{
    double minVal; ///< Минимальное значение
    double maxVal; ///< Максимальное значение
    double avgVal; ///< Среднее значение
};

/**
 * @brief Результаты расчёта производных показателей compressor station.
 */
struct DerivedStatResult
{
    double minVal;            ///< Минимальное значение
    double maxVal;            ///< Максимальное значение
    double avgVal;            ///< Среднее значение всех измерений
    double averageFlow;       ///< Средняя производительность, м³/мин
    double integralFlow;      ///< Интегральный расход / выработка воздуха, м³
    double runtimeHours;      ///< Наработка, ч
    double energyKwh;         ///< Энергопотребление, кВт·ч
    double energyIntensity;   ///< Энергоёмкость, кВт·ч/м³
    double intervalMinutes;   ///< Шаг дискретизации, мин
    int sampleCount;          ///< Количество учтённых измерений
    int flowSampleCount;      ///< Количество измерений расхода
    int cycleCount;           ///< Количество циклов опроса
};

/**
 * @brief Калькулятор статистики и производных показателей.
 */
class StatCalculator
{
public:
    /**
     * @brief Рассчитать базовую статистику по массиву значений.
     * @param history История значений
     * @return Минимум, максимум и среднее; для пустого массива — нули
     */
    StatResult calculate(const std::vector<double>& history);

    /**
     * @brief Рассчитать производные показатели по всей истории измерений.
     * @param measurements Структурированные измерения
     * @param intervalMinutes Шаг дискретизации в минутах (по умолчанию 1)
     * @param compressorPowerKw Установленная мощность для оценки энергопотребления
     */
    DerivedStatResult calculateDerived(const std::vector<MeasurementRecord>& measurements,
                                       double intervalMinutes = 1.0,
                                       double compressorPowerKw = 75.0) const;

    /**
     * @brief Рассчитать производные показатели за интервал времени.
     * @param measurements Структурированные измерения
     * @param from Начало интервала (0 — без нижней границы)
     * @param to Конец интервала (0 — без верхней границы)
     * @param intervalMinutes Шаг дискретизации в минутах
     * @param compressorPowerKw Установленная мощность, кВт
     */
    DerivedStatResult calculateDerived(const std::vector<MeasurementRecord>& measurements,
                                       std::time_t from,
                                       std::time_t to,
                                       double intervalMinutes = 1.0,
                                       double compressorPowerKw = 75.0) const;
};

#endif