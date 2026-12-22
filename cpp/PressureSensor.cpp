#include "PressureSensor.h"

PressureSensor::PressureSensor(std::string name_, double low, double high)
    : Sensor(name_, low, high)
{
}

void PressureSensor::setTestValue(double v)
{
    Sensor::setTestValue(v);
}

// 这里一定要带上 const！
double PressureSensor::getValue() const
{
    return Sensor::getValue();
}

// 同样带上 const
bool PressureSensor::isOverLimit() const
{
    return Sensor::isOverLimit();
}
