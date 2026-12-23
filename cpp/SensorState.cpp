#include "SensorState.h"
#include "Sensor.h"
#include "Observer.h"

AlarmLevel NormalState::level() const
{
    return AlarmLevel::NORMAL;
}

std::string NormalState::name() const
{
    return "НОРМА";
}

void NormalState::notify(Observer*, Sensor*) const
{
    // В нормальном состоянии уведомления не требуются.
}

AlarmLevel WarningState::level() const
{
    return AlarmLevel::WARNING;
}

std::string WarningState::name() const
{
    return "ПРЕДУПРЕЖДЕНИЕ";
}

void WarningState::notify(Observer* observer, Sensor* sensor) const
{
    if (observer && sensor)
        observer->onWarning(sensor);
}

AlarmLevel AlarmState::level() const
{
    return AlarmLevel::ALARM;
}

std::string AlarmState::name() const
{
    return "АВАРИЯ";
}

void AlarmState::notify(Observer* observer, Sensor* sensor) const
{
    if (observer && sensor)
        observer->onAlarm(sensor);
}

const SensorState& stateForLevel(AlarmLevel level)
{
    static NormalState normal;
    static WarningState warning;
    static AlarmState alarm;

    switch (level)
    {
    case AlarmLevel::WARNING:
        return warning;
    case AlarmLevel::ALARM:
        return alarm;
    case AlarmLevel::NORMAL:
    default:
        return normal;
    }
}