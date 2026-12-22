/**
 * @file Sensor.h
 * @brief Базовый класс датчика технологического параметра.
 */
#ifndef SENSOR_H
#define SENSOR_H

#include <string>

/**
 * @brief Базовый класс датчика: название, текущее значение и пороги.
 *
 * От Sensor наследуются конкретные типы датчиков (температура, давление,
 * расход, вибрация, точка росы). Класс хранит значение и проверяет его
 * на выход за пределы диапазона [lowerThreshold, upperThreshold].
 */
class Sensor
{
protected:
    std::string name;          ///< Название датчика (например, «Температура»)
    double value;              ///< Текущее (измеренное) значение
    double lowerThreshold;     ///< Нижняя граница допустимого диапазона
    double upperThreshold;     ///< Верхняя граница допустимого диапазона

public:
    /**
     * @brief Конструктор датчика.
     * @param name_ Название датчика
     * @param low Нижняя граница диапазона
     * @param high Верхняя граница диапазона
     */
    Sensor(std::string name_, double low, double high);

    /**
     * @brief Задать значение датчика (тестовое или измеренное).
     * @param v Новое значение
     */
    virtual void setTestValue(double v);

    /// @return Текущее значение датчика
    virtual double getValue() const;

    /// @return Название датчика
    std::string getName() const;

    /// @return Нижняя граница диапазона
    double getLower() const;

    /// @return Верхняя граница диапазона
    double getUpper() const;

    /**
     * @brief Проверить выход значения за допустимый диапазон.
     * @return true, если значение меньше нижнего или больше верхнего порога
     */
    virtual bool isOverLimit() const;

    /// @return Нижний порог (псевдоним getLower)
    double getLowerThreshold() const;

    /// @return Верхний порог (псевдоним getUpper)
    double getUpperThreshold() const;
};
#endif