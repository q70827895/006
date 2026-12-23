#include "PressureSensor.h"

PressureSensor::PressureSensor(std::string name_, double low, double high)
    : Sensor(name_, low, high)
{
}

PressureSensor::PressureSensor(std::string name_, double lowAlarm, double lowWarning,
                               double highWarning, double highAlarm, std::string unit_)
    : Sensor(name_, lowAlarm, lowWarning, highWarning, highAlarm, unit_)
{
}

void PressureSensor::setTestValue(double v)
{
    Sensor::setTestValue(v);
}

double PressureSensor::getValue() const
{
    return Sensor::getValue();
}

bool PressureSensor::isOverLimit() const
{
    return Sensor::isOverLimit();
}