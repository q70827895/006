#ifndef VIBRATIONSENSOR_H
#define VIBRATIONSENSOR_H

#include "Sensor.h"

class VibrationSensor : public Sensor
{
public:
    VibrationSensor(std::string name_,double low, double high)
        : Sensor("вибрации", low, high)
    {
    }
    double getValue() const override;
};
#endif
