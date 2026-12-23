#include "Sensor.h"
#include <utility>

Sensor::Sensor(std::string name_, double low, double high)
    : name(name_),
      unit(),
      value(0),
      lowerThreshold(low),
      upperThreshold(high),
      lowerWarningThreshold(low),
      upperWarningThreshold(high)
{
}

Sensor::Sensor(std::string name_, double lowAlarm, double lowWarning,
               double highWarning, double highAlarm, std::string unit_)
    : name(name_),
      unit(std::move(unit_)),
      value(0),
      lowerThreshold(lowAlarm),
      upperThreshold(highAlarm),
      lowerWarningThreshold(lowWarning),
      upperWarningThreshold(highWarning)
{
}

void Sensor::setTestValue(double v)
{
    value = v;
}

double Sensor::getValue() const
{
    return value;
}

std::string Sensor::getName() const
{
    return name;
}

const std::string& Sensor::getUnit() const
{
    return unit;
}

double Sensor::getLower() const
{
    return lowerThreshold;
}

double Sensor::getUpper() const
{
    return upperThreshold;
}

double Sensor::getLowerWarning() const
{
    return lowerWarningThreshold;
}

double Sensor::getUpperWarning() const
{
    return upperWarningThreshold;
}

double Sensor::getLowerAlarm() const
{
    return lowerThreshold;
}

double Sensor::getUpperAlarm() const
{
    return upperThreshold;
}

AlarmLevel Sensor::evaluateState() const
{
    if (value < lowerThreshold || value > upperThreshold)
        return AlarmLevel::ALARM;

    if (value < lowerWarningThreshold || value > upperWarningThreshold)
        return AlarmLevel::WARNING;

    return AlarmLevel::NORMAL;
}

const SensorState& Sensor::getState() const
{
    return stateForLevel(evaluateState());
}

bool Sensor::isOverLimit() const
{
    return evaluateState() == AlarmLevel::ALARM;
}

bool Sensor::isWarning() const
{
    return evaluateState() == AlarmLevel::WARNING;
}

double Sensor::getLowerThreshold() const
{
    return lowerThreshold;
}

double Sensor::getUpperThreshold() const
{
    return upperThreshold;
}