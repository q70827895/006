/**
 * @file FlowSensor.h
 * @brief Датчик расхода сжатого воздуха.
 */
#ifndef FLOWSENSOR_H
#define FLOWSENSOR_H
#include "Sensor.h"

/**
 * @brief Датчик расхода (м³/мин).
 */
class FlowSensor : public Sensor
{
public:
    /**
     * @brief Конструктор датчика расхода.
     * @param name_ Название датчика из конфигурации
     * @param low Нижняя граница диапазона
     * @param high Верхняя граница диапазона
     */
    FlowSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high) {
    }
};
#endif