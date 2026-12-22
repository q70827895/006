/**
 * @file PressureSensor.h
 * @brief Датчик давления в ресивере/магистрали.
 */
#ifndef PRESSURESENSOR_H
#define PRESSURESENSOR_H

#include "Sensor.h"
#include <string>

/**
 * @brief Датчик давления (МПа).
 */
class PressureSensor : public Sensor
{
public:
    /**
     * @brief Конструктор датчика давления.
     * @param name_ Название датчика из конфигурации
     * @param low Нижняя граница диапазона
     * @param high Верхняя граница диапазона
     */
    PressureSensor(std::string name_, double low, double high);

    /// @copydoc Sensor::setTestValue
    void setTestValue(double v) override;

    /// @copydoc Sensor::getValue
    double getValue() const override;

    /// @copydoc Sensor::isOverLimit
    bool isOverLimit() const override;
};

#endif