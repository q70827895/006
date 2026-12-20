#include "Logger.h"

Logger::Logger(const std::string& fileName)
{
    m_file.open(fileName, std::ios::app);
}

Logger::~Logger()
{
    if (m_file.is_open())
        m_file.close();
}

void Logger::update(const std::string& message)
{
    if (m_file.is_open())
    {
        m_file << message << "\n";
    }
}
