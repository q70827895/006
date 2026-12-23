/**
 * @file VibrationSensor.h
 * @brief Датчик вибрации компрессора.
 */
#ifndef VIBRATIONSENSOR_H
#define VIBRATIONSENSOR_H

#include "Sensor.h"

/**
 * @brief Датчик вибрации (мм/с).
 */
class VibrationSensor : public Sensor
{
public:
    VibrationSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high)
    {
    }

    VibrationSensor(std::string name_, double lowAlarm, double lowWarning,
                    double highWarning, double highAlarm, std::string unit_)
        : Sensor(name_, lowAlarm, lowWarning, highWarning, highAlarm, unit_)
    {
    }
};

#endif