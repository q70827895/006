#include "DataSourceStrategy.h"
#include <random>

namespace
{
/**
 * @brief Единый генератор для режима симуляции.
 *
 * std::mt19937 с равномерным распределением даёт независимые от платформы
 * и более равномерные значения, чем rand() % 1000.
 */
std::mt19937& simulationEngine()
{
    static std::mt19937 engine{std::random_device{}()};
    return engine;
}
} // namespace

bool SimulationStrategy::next(double& out, double lo, double hi)
{
    const double low = (lo < hi) ? lo : hi;
    const double high = (lo < hi) ? hi : lo;
    std::uniform_real_distribution<double> distribution(low, high);
    out = distribution(simulationEngine());
    return true;
}

std::string SimulationStrategy::name() const
{
    return "симуляция (случайные значения)";
}

bool ManualStrategy::next(double&, double, double)
{
    return false;
}

std::string ManualStrategy::name() const
{
    return "ручной ввод (меню, пункт 2)";
}

bool LogFileStrategy::next(double& out, double, double)
{
    if (!m_file.is_open())
        return false;
    return static_cast<bool>(m_file >> out);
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
