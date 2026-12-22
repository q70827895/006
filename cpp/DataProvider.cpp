#include "DataProvider.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

DataProvider* DataProvider::instance = nullptr;

DataProvider::DataProvider()
    : source(DataSource::SIMULATION)
{
    srand((unsigned)time(nullptr));
}

DataProvider::~DataProvider()
{
    if (logFile.is_open())
        logFile.close();
}

DataProvider* DataProvider::getInstance()
{
    if (!instance)
        instance = new DataProvider();
    return instance;
}

void DataProvider::setSource(DataSource src)
{
    source = src;
    std::cout << "Источник измерений: " << getSourceName() << "\n";
}

DataSource DataProvider::getSource() const
{
    return source;
}

std::string DataProvider::getSourceName() const
{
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
    source = isSim ? DataSource::SIMULATION : DataSource::LOG_FILE;
    if (isSim)
        std::cout << "Активен режим случайной симуляции\n";
    else
        std::cout << "Активен режим чтения из журнала\n";
}

bool DataProvider::openLogFile(const std::string& path)
{
    if (logFile.is_open())
        logFile.close();
    logFile.clear();
    logFile.open(path);
    if (!logFile.is_open())
    {
        std::cout << "Ошибка открытия журнала\n";
        return false;
    }
    return true;
}

void DataProvider::closeLogFile()
{
    if (logFile.is_open())
        logFile.close();
    logFile.clear();
}

bool DataProvider::tryGetNextValue(double& out)
{
    if (source == DataSource::SIMULATION)
    {
        // Случайное значение в диапазоне 0.0 ... 99.9
        out = (rand() % 1000) / 10.0;
        history.push_back(out);
        return true;
    }

    if (source == DataSource::LOG_FILE)
    {
        if (!logFile.is_open())
            return false;
        double val;
        if (!(logFile >> val))
            return false;
        out = val;
        history.push_back(out);
        return true;
    }

    // MANUAL: значение берётся из датчика (задано через пункт меню 2)
    return false;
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

const std::vector<double>& DataProvider::getHistory() const
{
    return history;
}

void DataProvider::clearHistory()
{
    history.clear();
    std::cout << "История измерений очищена\n";
}