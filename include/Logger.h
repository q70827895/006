/**
 * @file Logger.h
 * @brief Подписчик, записывающий события в текстовый лог-файл.
 */
#ifndef LOGGER_H
#define LOGGER_H

#include "Subscriber.h"
#include <fstream>
#include <string>

/**
 * @brief Подписчик паттерна Observer: запись событий в текстовый лог-файл.
 *
 * Файл открывается в режиме дозаписи (std::ios::app). Каждая запись
 * снабжается отметкой времени [ГГГГ-ММ-ДД ЧЧ:ММ:СС].
 */
class Logger : public Subscriber
{
private:
    std::ofstream m_file; ///< Выходной файл журнала событий

public:
    /**
     * @brief Открыть (или дозаписать) лог-файл.
     * @param fileName Путь к файлу журнала (например, "events.log")
     */
    explicit Logger(const std::string& fileName);

    ~Logger() override;

    /**
     * @brief Записать событие с отметкой времени в лог-файл.
     * @param message Текст события
     */
    void update(const std::string& message) override;
};

#endif