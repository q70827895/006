#ifndef TEMPSENSOR_H
#define TEMPSENSOR_H

#include "Sensor.h"

class TempSensor : public Sensor
{
public:
    TempSensor(std::string name_, double low, double high)
        : Sensor("температура", low, high) {
    }
};

#endif
