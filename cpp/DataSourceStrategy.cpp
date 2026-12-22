#include "DataSourceStrategy.h"
#include <cstdlib>

bool SimulationStrategy::next(double& out)
{
    out = (rand() % 1000) / 10.0;
    return true;
}

std::string SimulationStrategy::name() const
{
    return "симуляция (случайные значения)";
}

bool ManualStrategy::next(double&)
{
    return false;
}

std::string ManualStrategy::name() const
{
    return "ручной ввод (меню, пункт 2)";
}

bool LogFileStrategy::next(double& out)
{
    if (!m_file.is_open())
        return false;
    if (!(m_file >> out))
        return false;
    return true;
}

std::string LogFileStrategy::name() const
{
    return "файл журнала";
}

bool LogFileStrategy::open(const std::string& path)
{
    close();
    m_file.clear();
    m_file.open(path);
    return m_file.is_open();
}

void LogFileStrategy::close()
{
    if (m_file.is_open())
        m_file.close();
    m_file.clear();
}