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
    FlowSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high)
    {
        nominalLo_ = 5.0;
        nominalHi_ = 12.0;
    }

    FlowSensor(std::string name_, double lowAlarm, double lowWarning,
               double highWarning, double highAlarm, std::string unit_)
        : Sensor(name_, lowAlarm, lowWarning, highWarning, highAlarm, unit_)
    {
        nominalLo_ = 5.0;
        nominalHi_ = 12.0;
    }
};

#endif