/**
 * @file StatCalculator.h
 * @brief Расчёт статистических показателей по истории измерений.
 */
#ifndef STATCALCULATOR_H
#define STATCALCULATOR_H

#include <vector>

/**
 * @brief Результаты расчёта статистики.
 */
struct StatResult
{
    double minVal; ///< Минимальное значение
    double maxVal; ///< Максимальное значение
    double avgVal; ///< Среднее значение
};

/**
 * @brief Калькулятор производных показателей (минимум, максимум, среднее).
 */
class StatCalculator
{
public:
    /**
     * @brief Рассчитать статистику по массиву измерений.
     * @param history История измерений
     * @return Минимум, максимум и среднее; для пустого массива — нули
     */
    StatResult calculate(const std::vector<double>& history);
};

#endif