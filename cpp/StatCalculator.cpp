#include "StatCalculator.h"
#include <algorithm>
#include <numeric>
#include <iostream>

StatResult StatCalculator::calculate(const std::vector<double>& history)
{
    StatResult res{};
    if (history.empty())
    {
        std::cout << "Нет исторических данных\n";
        res.minVal = res.maxVal = res.avgVal = 0;
        return res;
    }
    res.minVal = *std::min_element(history.begin(), history.end());
    res.maxVal = *std::max_element(history.begin(), history.end());
    double sum = std::accumulate(history.begin(), history.end(), 0.0);
    res.avgVal = sum / history.size();
    return res;
}
