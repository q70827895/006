/**
 * @file ConsoleNotifier.h
 * @brief Наблюдатель (Observer), выводящий аварийные сообщения в консоль.
 */
#ifndef CONSOLENOTIFIER_H
#define CONSOLENOTIFIER_H

#include "Sensor.h"
#include "Obsever.h"
#include <iostream>
#include <string>

/**
 * @brief Наблюдатель паттерна Observer: печать тревоги в консоль.
 */
class ConsoleNotifier : public Observer
{
public:
    /**
     * @brief Вывести в консоль аварийное сообщение по датчику.
     * @param s Датчик, значение которого вышло за допустимый диапазон
     */
    void onAlarm(Sensor* s) override
    {
        std::cout << "\n!!! ALARM !!! Sensor !!! " << s->getName()
            << " | Value out of range. Current value = "
            << s->getValue() << "\n";
    }
};

#endif