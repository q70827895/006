/**
 * @file DewPointSensor.h
 * @brief Датчик точки росы.
 */
#ifndef DEWPOINTSENSOR_H
#define DEWPOINTSENSOR_H

#include "Sensor.h"

/**
 * @brief Датчик точки росы (°C).
 */
class DewPointSensor : public Sensor
{
public:
    DewPointSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high)
    {
    }

    DewPointSensor(std::string name_, double lowAlarm, double lowWarning,
                   double highWarning, double highAlarm, std::string unit_)
        : Sensor(name_, lowAlarm, lowWarning, highWarning, highAlarm, unit_)
    {
    }
};

#endif