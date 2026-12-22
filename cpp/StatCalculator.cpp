#include "StatCalculator.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <string>

namespace
{
bool isFlowRecord(const MeasurementRecord& r)
{
    return r.unit.find("м³/мин") != std::string::npos ||
           r.unit.find("m3/min") != std::string::npos ||
           r.sensorName.find("Расход") != std::string::npos ||
           r.sensorName.find("Flow") != std::string::npos;
}
} // namespace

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

DerivedStatResult StatCalculator::calculateDerived(
    const std::vector<MeasurementRecord>& measurements,
    double intervalMinutes,
    double compressorPowerKw) const
{
    return calculateDerived(measurements, 0, 0, intervalMinutes, compressorPowerKw);
}

DerivedStatResult StatCalculator::calculateDerived(
    const std::vector<MeasurementRecord>& measurements,
    std::time_t from,
    std::time_t to,
    double intervalMinutes,
    double compressorPowerKw) const
{
    DerivedStatResult res{};
    res.intervalMinutes = (intervalMinutes > 0.0) ? intervalMinutes : 1.0;

    std::vector<double> values;
    std::vector<double> flowValues;
    std::map<std::string, int> perSensorCount;

    for (const MeasurementRecord& r : measurements)
    {
        if (from > 0 && r.timestamp < from)
            continue;
        if (to > 0 && r.timestamp > to)
            continue;

        values.push_back(r.value);
        perSensorCount[r.sensorName]++;
        if (isFlowRecord(r))
            flowValues.push_back(r.value);
    }

    res.sampleCount = static_cast<int>(values.size());
    res.flowSampleCount = static_cast<int>(flowValues.size());
    if (values.empty())
        return res;

    res.minVal = *std::min_element(values.begin(), values.end());
    res.maxVal = *std::max_element(values.begin(), values.end());
    res.avgVal = std::accumulate(values.begin(), values.end(), 0.0) / values.size();

    for (const auto& entry : perSensorCount)
        res.cycleCount = std::max(res.cycleCount, entry.second);

    const double runtimeMinutes = res.cycleCount * res.intervalMinutes;
    res.runtimeHours = runtimeMinutes / 60.0;
    res.energyKwh = compressorPowerKw * res.runtimeHours;

    if (!flowValues.empty())
    {
        res.averageFlow = std::accumulate(flowValues.begin(), flowValues.end(), 0.0)
                          / flowValues.size();
        res.integralFlow = res.averageFlow * runtimeMinutes;
        if (res.integralFlow > 0.0)
            res.energyIntensity = res.energyKwh / res.integralFlow;
    }

    return res;
}