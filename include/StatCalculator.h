#ifndef STATCALCULATOR_H
#define STATCALCULATOR_H

#include <vector>

struct StatResult
{
    double minVal;
    double maxVal;
    double avgVal;
};

class StatCalculator
{
public:
    StatResult calculate(const std::vector<double>& history);
};

#endif
