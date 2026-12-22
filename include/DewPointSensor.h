/**
 * @file DewPointSensor.h
 * @brief Датчик точки росы.
 */
#ifndef DEWPOINTSENSOR_H
#define DEWPOINTSENSOR_H
#include "Sensor.h"

/**
 * @brief Датчик точки росы (°C).
 */
class DewPointSensor : public Sensor
{
public:
    /**
     * @brief Конструктор датчика точки росы.
     * @param name_ Название датчика из конфигурации
     * @param low Нижняя граница диапазона
     * @param high Верхняя граница диапазона
     */
    DewPointSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high) {
    }
};
#endif