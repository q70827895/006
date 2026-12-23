/**
 * @file PressureSensor.h
 * @brief Датчик давления в ресивере/магистрали.
 */
#ifndef PRESSURESENSOR_H
#define PRESSURESENSOR_H

#include "Sensor.h"
#include <string>

/**
 * @brief Датчик давления (МПа).
 */
class PressureSensor : public Sensor
{
public:
    PressureSensor(std::string name_, double low, double high);

    PressureSensor(std::string name_, double lowAlarm, double lowWarning,
                   double highWarning, double highAlarm, std::string unit_);

    /// @copydoc Sensor::setTestValue
    void setTestValue(double v) override;

    /// @copydoc Sensor::getValue
    double getValue() const override;

    /// @copydoc Sensor::isOverLimit
    bool isOverLimit() const override;
};

#endif