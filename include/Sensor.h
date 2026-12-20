#ifndef SENSOR_H
#define SENSOR_H

#include <string>

class Sensor
{
protected:
    std::string name;
    double value;
    double lowerThreshold;
    double upperThreshold;

public:
    Sensor(std::string name_, double low, double high);
    virtual void setTestValue(double v);
    virtual double getValue() const;
    std::string getName() const;
    double getLower() const;
    double getUpper() const;
    //  virtual bool isOverLimit() const;
    virtual bool isOverLimit() const;
    double getLowerThreshold() const;
    double getUpperThreshold() const;
};
#endif
