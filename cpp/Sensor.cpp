#include "Sensor.h"
#include <utility>

// Двухпороговый конструктор сводится к четырёхпороговому:
// предупредительные границы совпадают с аварийными.
Sensor::Sensor(std::string name_, double low, double high)
    : Sensor(std::move(name_), low, low, high, high, std::string())
{
}

Sensor::Sensor(std::string name_, double lowAlarm, double lowWarning,
               double highWarning, double highAlarm, std::string unit_)
    : name(std::move(name_)),
      unit(std::move(unit_)),
      value(0.0),
      lowerThreshold(lowAlarm),
      upperThreshold(highAlarm),
      lowerWarningThreshold(lowWarning),
      upperWarningThreshold(highWarning)
{
}

AlarmLevel Sensor::evaluateState() const
{
    if (value < lowerThreshold || value > upperThreshold)
        return AlarmLevel::ALARM;

    if (value < lowerWarningThreshold || value > upperWarningThreshold)
        return AlarmLevel::WARNING;

    return AlarmLevel::NORMAL;
}
