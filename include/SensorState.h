/**
 * @file SensorState.h
 * @brief Состояния датчика (паттерн State): НОРМА, ПРЕДУПРЕЖДЕНИЕ, АВАРИЯ.
 */
#ifndef SENSORSTATE_H
#define SENSORSTATE_H

#include <string>

class Sensor;
class Observer;

/**
 * @brief Уровень состояния датчика.
 */
enum class AlarmLevel
{
    NORMAL,  ///< Значение в допустимом диапазоне
    WARNING, ///< Значение вышло за предупредительный порог
    ALARM    ///< Значение вышло за аварийный порог
};

/**
 * @brief Абстрактное состояние датчика (паттерн State).
 *
 * Каждое состояние само определяет своё название, уровень и способ
 * уведомления наблюдателей. Это позволяет вынести поведение состояний
 * из Monitor и избежать разрастания условных операторов.
 */
class SensorState
{
public:
    virtual ~SensorState() = default;

    /// @return Уровень состояния
    virtual AlarmLevel level() const = 0;

    /// @return Название состояния для консоли и журнала
    virtual std::string name() const = 0;

    /**
     * @brief Уведомить наблюдателя о текущем состоянии.
     * @param observer Наблюдатель
     * @param sensor Датчик, для которого определено состояние
     */
    virtual void notify(Observer* observer, Sensor* sensor) const = 0;
};

/// @brief Состояние «НОРМА».
class NormalState : public SensorState
{
public:
    AlarmLevel level() const override;
    std::string name() const override;
    void notify(Observer* observer, Sensor* sensor) const override;
};

/// @brief Состояние «ПРЕДУПРЕЖДЕНИЕ».
class WarningState : public SensorState
{
public:
    AlarmLevel level() const override;
    std::string name() const override;
    void notify(Observer* observer, Sensor* sensor) const override;
};

/// @brief Состояние «АВАРИЯ».
class AlarmState : public SensorState
{
public:
    AlarmLevel level() const override;
    std::string name() const override;
    void notify(Observer* observer, Sensor* sensor) const override;
};

/**
 * @brief Получить объект состояния по уровню.
 * @param level Уровень состояния
 * @return Ссылка на статический объект соответствующего состояния
 */
const SensorState& stateForLevel(AlarmLevel level);

#endif