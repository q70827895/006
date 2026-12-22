#include "Monitor.h"
#include "Sensor.h"
#include "SensorState.h"
#include "Obsever.h"
#include "Subscriber.h"
#include "DataProvider.h"
#include <iostream>
#include <sstream>

Monitor::Monitor()
{
}

void Monitor::addSensor(Sensor* s)
{
    if (s)
        sensorList.push_back(s);
}

void Monitor::addObserver(Observer* obs)
{
    if (obs)
        observers.push_back(obs);
}

void Monitor::addEventSubscriber(Subscriber* sub)
{
    if (sub)
        eventSubscribers.push_back(sub);
}

void Monitor::logEvent(const std::string& message)
{
    m_events.push_back(message);
    for (Subscriber* sub : eventSubscribers)
        sub->update(message);
}

void Monitor::checkAllSensor()
{
    DataProvider* dp = DataProvider::getInstance();

    if (sensorList.empty())
    {
        std::cout << "\nНет датчиков. Сначала загрузите конфигурацию (пункт 4).\n";
        return;
    }

    std::cout << "\n=== Проверка порогов запущена ===\n";
    std::cout << "Источник измерений: " << dp->getSourceName() << "\n";
    logEvent("=== Проверка порогов запущена, источник: " + dp->getSourceName() + " ===");

    for (Sensor* s : sensorList)
    {
        double val = s->getValue();

        // В режимах симуляции и чтения журнала новое значение берём у DataProvider.
        // В ручном режиме (MANUAL) используется значение, заданное через пункт меню 2.
        if (dp->getSource() != DataSource::MANUAL)
        {
            double nextVal = 0.0;
            if (!dp->tryGetNextValue(nextVal))
            {
                std::string msg =
                    "Источник измерений не дал значения (журнал пуст или закончился), "
                    "проверка остановлена на датчике: " + s->getName();
                std::cout << msg << "\n";
                logEvent(msg);
                return;
            }
            val = nextVal;
            s->setTestValue(val); // сохраняем измеренное значение в датчике
            dp->addMeasurement(s->getName(), s->getUnit(), val);
        }

        const SensorState& state = s->getState();
        std::ostringstream oss;
        oss << "Датчик: " << s->getName()
            << " | Значение: " << val << " " << s->getUnit()
            << " | Диапазон: [" << s->getLower() << " ; " << s->getUpper() << "]"
            << " | Состояние: " << state.name();

        std::cout << oss.str() << "\n";
        logEvent(oss.str());

        if (state.level() == AlarmLevel::WARNING)
        {
            std::cout << ">>> Предупреждение!" << std::endl;
            for (Observer* obs : observers)
                state.notify(obs, s);
        }
        else if (state.level() == AlarmLevel::ALARM)
        {
            std::cout << ">>> Срабатывает тревога!" << std::endl;
            for (Observer* obs : observers)
                state.notify(obs, s);
        }
    }

    std::cout << "=== Проверка завершена ===\n";
    logEvent("=== Проверка завершена ===");
}

Sensor* Monitor::getSensorByIndex(int idx)
{
    if (idx >= 0 && idx < (int)sensorList.size())
        return sensorList[idx];
    return nullptr;
}

int Monitor::getSensorCount() const
{
    return (int)sensorList.size();
}

std::vector<double> Monitor::getHistoryData() const
{
    return m_history;
}

const std::vector<std::string>& Monitor::getEvents() const
{
    return m_events;
}