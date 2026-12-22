#include "Logger.h"
#include <ctime>
#include <iomanip>
#include <sstream>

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

    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &now);
#else
    tmBuf = *std::localtime(&now);
#endif

    std::ostringstream oss;
    oss << "[" << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S") << "] " << message;
    m_file << oss.str() << "\n";
    m_file.flush();
}