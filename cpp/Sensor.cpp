#include "Sensor.h"

Sensor::Sensor(std::string name_, double low, double high)
    : name(name_), value(0), lowerThreshold(low), upperThreshold(high)
{
}

void Sensor::setTestValue(double v)
{
    value = v;
}

double Sensor::getValue() const
{
    return value;
}

std::string Sensor::getName() const
{
    return name;
}

double Sensor::getLower() const
{
    return lowerThreshold;
}

double Sensor::getUpper() const
{
    return upperThreshold;
}

bool Sensor::isOverLimit() const
{
   return value < lowerThreshold || value > upperThreshold;
}

double Sensor::getLowerThreshold() const
{
    return lowerThreshold;
}

double Sensor::getUpperThreshold() const
{
    return upperThreshold;
}
