#ifndef LOGGER_H
#define LOGGER_H

#include "Subscriber.h"
#include <fstream>
#include <string>

/**
 * @brief Подписчик: запись событий в текстовый лог‑файл
 */
class Logger : public Subscriber
{
private:
    std::ofstream m_file;
public:
    explicit Logger(const std::string& fileName);
    ~Logger() override;
    void update(const std::string& message) override;
};

#endif
