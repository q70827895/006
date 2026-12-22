/**
 * @file TempSensor.h
 * @brief Датчик температуры сжатого воздуха/масла.
 */
#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

#include "Sensor.h"

/**
 * @brief Датчик температуры (°C).
 */
class TempSensor : public Sensor
{
public:
    /**
     * @brief Конструктор датчика температуры.
     * @param name_ Название датчика из конфигурации
     * @param low Нижняя граница диапазона
     * @param high Верхняя граница диапазона
     */
    TempSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high)
    {
    }
};

#endif