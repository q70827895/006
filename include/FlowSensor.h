#ifndef FLOWSENSOR_H
#define FLOWSENSOR_H
#include "Sensor.h"

class FlowSensor : public Sensor
{
public:
    FlowSensor(std::string name_,double low, double high)
        : Sensor("расхода", low, high) {
    }
};
#endif
