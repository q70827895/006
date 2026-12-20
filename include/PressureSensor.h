#pragma once
#include "Sensor.h"
#include <string>

class PressureSensor : public Sensor  
{
public:
public:
    PressureSensor(std::string name_, double low, double high);

    void setTestValue(double v) override;
    double getValue() const override;  
    bool isOverLimit() const override;
};
