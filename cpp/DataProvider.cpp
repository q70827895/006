#include "DataProvider.h"
#include "DataSourceStrategy.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iterator>

DataProvider* DataProvider::instance = nullptr;

DataProvider::DataProvider()
    : source(DataSource::SIMULATION),
      strategy(std::make_unique<SimulationStrategy>())
{
    srand((unsigned)time(nullptr));
}

DataProvider::~DataProvider() = default;

DataProvider* DataProvider::getInstance()
{
    if (!instance)
        instance = new DataProvider();
    return instance;
}

void DataProvider::setSource(DataSource src)
{
    source = src;
    switch (src)
    {
    case DataSource::SIMULATION:
        strategy = std::make_unique<SimulationStrategy>();
        break;
    case DataSource::MANUAL:
        strategy = std::make_unique<ManualStrategy>();
        break;
    case DataSource::LOG_FILE:
        strategy = std::make_unique<LogFileStrategy>();
        break;
    }
    std::cout << "Источник измерений: " << getSourceName() << "\n";
}

DataSource DataProvider::getSource() const
{
    return source;
}

std::string DataProvider::getSourceName() const
{
    if (strategy)
        return strategy->name();

    switch (source)
    {
    case DataSource::SIMULATION:
        return "симуляция (случайные значения)";
    case DataSource::MANUAL:
        return "ручной ввод (меню, пункт 2)";
    case DataSource::LOG_FILE:
        return "файл журнала";
    }
    return "неизвестно";
}

void DataProvider::setSimMode(bool isSim)
{
    setSource(isSim ? DataSource::SIMULATION : DataSource::LOG_FILE);
    if (isSim)
        std::cout << "Активен режим случайной симуляции\n";
    else
        std::cout << "Активен режим чтения из журнала\n";
}

bool DataProvider::openLogFile(const std::string& path)
{
    if (source != DataSource::LOG_FILE || !strategy)
        setSource(DataSource::LOG_FILE);

    if (!strategy->open(path))
    {
        std::cout << "Ошибка открытия журнала\n";
        return false;
    }
    return true;
}

void DataProvider::closeLogFile()
{
    if (strategy)
        strategy->close();
}

bool DataProvider::tryGetNextValue(double& out)
{
    if (!strategy)
        return false;
    if (!strategy->next(out))
        return false;

    history.push_back(out);
    return true;
}

double DataProvider::getNextValue()
{
    double val = 0.0;
    if (tryGetNextValue(val))
        return val;
    return -1;
}

void DataProvider::addManualValue(double val)
{
    history.push_back(val);
    std::cout << "Ручное значение сохранено в историю: " << val << "\n";
}

void DataProvider::addManualMeasurement(double val, const std::string& sensorName,
                                        const std::string& unit)
{
    history.push_back(val);
    measurements.push_back(MeasurementRecord{sensorName, unit, val, std::time(nullptr)});
    std::cout << "Ручное значение сохранено в историю: " << val << "\n";
}

void DataProvider::addMeasurement(const std::string& sensorName,
                                  const std::string& unit, double val)
{
    measurements.push_back(MeasurementRecord{sensorName, unit, val, std::time(nullptr)});
}

const std::vector<double>& DataProvider::getHistory() const
{
    return history;
}

const std::vector<MeasurementRecord>& DataProvider::getMeasurements() const
{
    return measurements;
}

std::vector<MeasurementRecord> DataProvider::getMeasurementsSince(std::time_t from) const
{
    if (from <= 0)
        return measurements;

    std::vector<MeasurementRecord> result;
    std::copy_if(measurements.begin(), measurements.end(), std::back_inserter(result),
                 [from](const MeasurementRecord& r) { return r.timestamp >= from; });
    return result;
}

void DataProvider::clearHistory()
{
    history.clear();
    measurements.clear();
    std::cout << "История измерений очищена\n";
}