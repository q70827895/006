/**
 * @file Sensor.h
 * @brief Базовый класс датчика технологического параметра.
 */
#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include "SensorState.h"

/**
 * @brief Базовый класс датчика: название, значение, единица измерения и пороги.
 *
 * Поддерживаются четыре порога:
 * lowerAlarm <= lowerWarning <= upperWarning <= upperAlarm.
 * Значение вне [lowerAlarm, upperAlarm] — АВАРИЯ, вне
 * [lowerWarning, upperWarning] — ПРЕДУПРЕЖДЕНИЕ, иначе НОРМА.
 */
class Sensor
{
protected:
    std::string name;                    ///< Название датчика
    std::string unit;                    ///< Единица измерения (МПа, °C и т.п.)
    double value;                        ///< Текущее (измеренное) значение
    double lowerThreshold;               ///< Нижний аварийный порог
    double upperThreshold;               ///< Верхний аварийный порог
    double lowerWarningThreshold;        ///< Нижний предупредительный порог
    double upperWarningThreshold;        ///< Верхний предупредительный порог

public:
    /**
     * @brief Конструктор для старого двухпорогового формата.
     * @param name_ Название датчика
     * @param low Нижняя граница (одновременно аварийный и предупредительный порог)
     * @param high Верхняя граница (одновременно аварийный и предупредительный порог)
     */
    Sensor(std::string name_, double low, double high);

    /**
     * @brief Конструктор с четырьмя порогами и единицей измерения.
     * @param name_ Название датчика
     * @param lowAlarm Нижний аварийный порог
     * @param lowWarning Нижний предупредительный порог
     * @param highWarning Верхний предупредительный порог
     * @param highAlarm Верхний аварийный порог
     * @param unit_ Единица измерения
     */
    Sensor(std::string name_, double lowAlarm, double lowWarning,
           double highWarning, double highAlarm, std::string unit_);

    /**
     * @brief Задать значение датчика (тестовое или измеренное).
     * @param v Новое значение
     */
    virtual void setTestValue(double v);

    /// @return Текущее значение датчика
    virtual double getValue() const;

    /// @return Название датчика
    std::string getName() const;

    /// @return Единица измерения
    const std::string& getUnit() const;

    /// @return Нижний аварийный порог
    double getLower() const;

    /// @return Верхний аварийный порог
    double getUpper() const;

    /// @return Нижний предупредительный порог
    double getLowerWarning() const;

    /// @return Верхний предупредительный порог
    double getUpperWarning() const;

    /// @return Нижний аварийный порог
    double getLowerAlarm() const;

    /// @return Верхний аварийный порог
    double getUpperAlarm() const;

    /**
     * @brief Определить трёхуровневое состояние по текущему значению.
     * @return NORMAL, WARNING или ALARM
     */
    AlarmLevel evaluateState() const;

    /**
     * @brief Получить объект состояния (паттерн State).
     * @return Ссылка на состояние, соответствующее текущему значению
     */
    const SensorState& getState() const;

    /**
     * @brief Проверить выход значения за аварийный диапазон.
     * @return true, если значение меньше нижнего или больше верхнего аварийного порога
     */
    virtual bool isOverLimit() const;

    /// @return true, если текущее значение находится в состоянии ПРЕДУПРЕЖДЕНИЕ
    bool isWarning() const;

    /// @return Нижний порог (псевдоним getLower)
    double getLowerThreshold() const;

    /// @return Верхний порог (псевдоним getUpper)
    double getUpperThreshold() const;
};

#endif