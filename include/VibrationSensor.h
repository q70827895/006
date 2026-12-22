/**
 * @file VibrationSensor.h
 * @brief Датчик вибрации компрессора.
 */
#ifndef VIBRATIONSENSOR_H
#define VIBRATIONSENSOR_H

#include "Sensor.h"

/**
 * @brief Датчик вибрации (мм/с).
 */
class VibrationSensor : public Sensor
{
public:
    /**
     * @brief Конструктор датчика вибрации.
     * @param name_ Название датчика из конфигурации
     * @param low Нижняя граница диапазона
     * @param high Верхняя граница диапазона
     */
    VibrationSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high)
    {
    }
};
#endif