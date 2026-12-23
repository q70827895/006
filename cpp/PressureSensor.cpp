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
