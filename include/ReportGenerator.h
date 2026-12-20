#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <vector>
#include <string>
#include "StatCalculator.h"

class ReportGenerator
{
public:
    bool makeReport(const std::vector<double>& history, const std::string& outPath);
};

#endif
