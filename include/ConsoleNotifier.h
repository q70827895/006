/**
 * @file ConsoleNotifier.h
 * @brief Наблюдатель (Observer), выводящий предупреждения/аварии в консоль.
 */
#ifndef CONSOLENOTIFIER_H
#define CONSOLENOTIFIER_H

#include "Sensor.h"
#include "Observer.h"
#include <iostream>
#include <string>

/**
 * @brief Наблюдатель паттерна Observer: печать тревоги или предупреждения.
 */
class ConsoleNotifier : public Observer
{
public:
    /// @copydoc Observer::onAlarm
    void onAlarm(Sensor* s) override
    {
        std::cout << "\n!!! АВАРИЯ !!! " << s->getName()
                  << " | значение вне аварийного диапазона: "
                  << s->getValue() << " " << s->getUnit() << "\n";
    }

    /// @copydoc Observer::onWarning
    void onWarning(Sensor* s) override
    {
        std::cout << "\n! ПРЕДУПРЕЖДЕНИЕ: " << s->getName()
                  << " | значение " << s->getValue() << " " << s->getUnit()
                  << " вышло за предупредительный порог\n";
    }
};

#endif