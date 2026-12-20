#include "VibrationSensor.h"
#include <cstdlib>

double VibrationSensor::getValue() const
{
    double val = 1.0 + (rand() % 751) / 100.0;
    return val;
}
