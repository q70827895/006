/**
 * @file Subscriber.h
 * @brief Интерфейс подписчика на события монитора (журнал и т.п.).
 */
#ifndef SUBSCRIBER_H
#define SUBSCRIBER_H

#include <string>

/**
 * @brief Интерфейс подписчика на текстовые события монитора.
 *
 * Реализуется классом Logger (запись событий в файл). Monitor рассылает
 * сообщения всем зарегистрированным подписчикам через update().
 */
class Subscriber
{
public:
    /**
     * @brief Получить очередное событие монитора.
     * @param message Текст события
     */
    virtual void update(const std::string& message) = 0;

    virtual ~Subscriber() = default;
};

#endif