#ifndef SUBSCRIBER_H
#define SUBSCRIBER_H

#include <string>

/**
 * @brief Интерфейс подписчика паттерна Observer
 */
class Subscriber
{
public:
    virtual void update(const std::string& message) = 0;
    virtual ~Subscriber() = default;
};

#endif