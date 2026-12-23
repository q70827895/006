#include "Logger.h"
#include "TimeUtil.h"
#include <ctime>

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
    if (!m_file.is_open())
        return;

    // Формирование отметки времени вынесено в TimeUtil (используется и в отчёте).
    m_file << "[" << timeutil::formatTimestamp(std::time(nullptr)) << "] " << message << "\n";
    m_file.flush();
}
