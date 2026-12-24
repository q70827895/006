/**
 * @file TempSensor.h
 * @brief Датчик температуры сжатого воздуха/масла.
 */
#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

#include "Sensor.h"

/**
 * @brief Датчик температуры (°C).
 */
class TempSensor : public Sensor
{
public:
    TempSensor(std::string name_, double low, double high)
        : Sensor(name_, low, high)
    {
        nominalLo_ = 70.0;
        nominalHi_ = 115.0;
    }

    TempSensor(std::string name_, double lowAlarm, double lowWarning,
               double highWarning, double highAlarm, std::string unit_)
        : Sensor(name_, lowAlarm, lowWarning, highWarning, highAlarm, unit_)
    {
        nominalLo_ = 70.0;
        nominalHi_ = 115.0;
    }
};

#endif