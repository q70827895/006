#ifndef DEWPOINTSENSOR_H
#define DEWPOINTSENSOR_H
#include "Sensor.h"

class DewPointSensor : public Sensor
{
public:
    DewPointSensor(std::string name_,double low, double high)
        : Sensor("точки росы", low, high) {
    }
};
#endif
