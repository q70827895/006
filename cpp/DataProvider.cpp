#include "DataProvider.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

DataProvider* DataProvider::instance = nullptr;

DataProvider::DataProvider()
    : simulationMode(true)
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

void DataProvider::setSimMode(bool isSim)
{
    simulationMode = isSim;
    if (simulationMode)
        std::cout << "Активен режим случайной симуляции\n";
    else
        std::cout << "Активен режим чтения из журнала\n";
}

bool DataProvider::openLogFile(const std::string& path)
{
    if (logFile.is_open())
        logFile.close();
    logFile.open(path);
    if (!logFile.is_open())
    {
        std::cout << "Ошибка открытия журнала\n";
        return false;
    }
    return true;
}

double DataProvider::getNextValue()
{
    double val;
    if (simulationMode)
    {
        val = (rand() % 1000) / 10.0;
    }
    else
    {
        if (!(logFile >> val))
        {
            return -1;
        }
    }
    // 拿到的值自动存入历史
    history.push_back(val);
    return val;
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