/**
 * @file Sensor.h
 * @brief Базовый класс датчика технологического параметра.
 */
#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include <utility>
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
    double nominalLo_ = 0.0;              ///< Нижняя граница рабочего диапазона симуляции
    double nominalHi_ = 99.9;             ///< Верхняя граница рабочего диапазона симуляции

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

    virtual ~Sensor() = default;

    Sensor(const Sensor&) = default;
    Sensor& operator=(const Sensor&) = default;

    /**
     * @brief Задать значение датчика (тестовое или измеренное).
     * @param v Новое значение
     */
    virtual void setTestValue(double v) { value = v; }

    /// @return Текущее значение датчика
    virtual double getValue() const { return value; }

    /// @return Название датчика
    const std::string& getName() const { return name; }

    /// @return Единица измерения
    const std::string& getUnit() const { return unit; }

    /// @return Нижний аварийный порог
    double getLower() const { return lowerThreshold; }

    /// @return Верхний аварийный порог
    double getUpper() const { return upperThreshold; }

    /// @return Нижний предупредительный порог
    double getLowerWarning() const { return lowerWarningThreshold; }

    /// @return Верхний предупредительный порог
    double getUpperWarning() const { return upperWarningThreshold; }

    /// @return Нижний аварийный порог (псевдоним getLower)
    double getLowerAlarm() const { return lowerThreshold; }

    /// @return Верхний аварийный порог (псевдоним getUpper)
    double getUpperAlarm() const { return upperThreshold; }

    /// @return Нижний аварийный порог (псевдоним getLower)
    double getLowerThreshold() const { return lowerThreshold; }

    /// @return Верхний аварийный порог (псевдоним getUpper)
    double getUpperThreshold() const { return upperThreshold; }

    /**
     * @brief Рабочий диапазон для имитации измерений (минимальное, максимальное).
     * @return Пара (нижняя, верхняя) границы номинального диапазона
     */
    virtual std::pair<double, double> nominalRange() const
    {
        return {nominalLo_, nominalHi_};
    }

    /**
     * @brief Определить трёхуровневое состояние по текущему значению.
     * @return NORMAL, WARNING или ALARM
     */
    AlarmLevel evaluateState() const;

    /**
     * @brief Получить объект состояния (паттерн State).
     * @return Ссылка на состояние, соответствующее текущему значению
     */
    const SensorState& getState() const { return stateForLevel(evaluateState()); }

    /**
     * @brief Проверить выход значения за аварийный диапазон.
     * @return true, если значение меньше нижнего или больше верхнего аварийного порога
     */
    virtual bool isOverLimit() const { return evaluateState() == AlarmLevel::ALARM; }

    /// @return true, если текущее значение находится в состоянии ПРЕДУПРЕЖДЕНИЕ
    bool isWarning() const { return evaluateState() == AlarmLevel::WARNING; }
};

#endif
