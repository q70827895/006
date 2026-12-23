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
 *
 * Полностью наследует поведение Sensor: собственных переопределений методов
 * нет, класс задаёт только смысл измеряемого параметра и создаётся фабрикой
 * SensorFactory для имени «Давление».
 */
class PressureSensor : public Sensor
{
public:
    /**
     * @brief Конструктор для старого двухпорогового формата.
     * @param name_ Название датчика
     * @param low Нижняя граница
     * @param high Верхняя граница
     */
    PressureSensor(std::string name_, double low, double high);

    /**
     * @brief Конструктор с четырьмя порогами и единицей измерения.
     * @param name_ Название датчика
     * @param lowAlarm Нижний аварийный порог
     * @param lowWarning Нижний предупредительный порог
     * @param highWarning Верхний предупредительный порог
     * @param highAlarm Верхний аварийный порог
     * @param unit_ Единица измерения
     */
    PressureSensor(std::string name_, double lowAlarm, double lowWarning,
                   double highWarning, double highAlarm, std::string unit_);
};

#endif
