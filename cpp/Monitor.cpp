#include "Monitor.h"
#include "Compressor.h"
#include "DataProvider.h"
#include "Observer.h"
#include "Sensor.h"
#include "SensorState.h"
#include "Subscriber.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <sstream>

Monitor::Monitor() = default;

void Monitor::addSensor(Sensor* s)
{
    if (!s)
        return;

    // Датчик с таким названием уже зарегистрирован — не дублируем его.
    const auto existing = std::find_if(sensorList.begin(), sensorList.end(),
                                      [s](const Sensor* item) { return item->getName() == s->getName(); });
    if (existing == sensorList.end())
        sensorList.push_back(s);
}

void Monitor::clearSensors()
{
    sensorList.clear();
}

void Monitor::addCompressor(Compressor* c)
{
    if (c)
        compressors_.push_back(c);
}

int Monitor::getCompressorCount() const
{
    return static_cast<int>(compressors_.size());
}

void Monitor::checkCompressors()
{
    static std::mt19937 rng{std::random_device{}()};

    for (Compressor* c : compressors_)
    {
        if (!c)
            continue;

        c->sample(rng);
        std::ostringstream line;
        line << "Компрессор " << c->getId() << " (" << c->getName() << "): "
             << c->stateNameRu() << " (" << c->stateNameCn() << ")";

        // Состояние компрессора фиксируем как событие при каждом опросе,
        // как и значения датчиков; подписчики (журнал, экран) получают строку.
        logEvent(line.str());
        std::cout << line.str() << "\n";
    }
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

void Monitor::notifyObservers(const SensorState& state, Sensor* s)
{
    std::cout << (state.level() == AlarmLevel::ALARM ? ">>> Срабатывает тревога!"
                                                     : ">>> Предупреждение!")
              << std::endl;
    for (Observer* obs : observers)
        state.notify(obs, s); // поведение уведомления задаёт само состояние (State)
}

bool Monitor::checkSensor(Sensor* s)
{
    DataProvider* dp = DataProvider::getInstance();
    double value = s->getValue();

    // В режимах симуляции и чтения журнала новое значение берём у DataProvider.
    // В ручном режиме (MANUAL) используется значение, заданное через пункт меню 2.
    if (dp->getSource() != DataSource::MANUAL)
    {
        double nextValue = 0.0;
        const auto range = s->nominalRange();
        if (!dp->tryGetNextValue(nextValue, range.first, range.second))
        {
            const std::string msg =
                "Источник измерений не дал значения (журнал пуст или закончился), "
                "проверка остановлена на датчике: " + s->getName();
            std::cout << msg << "\n";
            logEvent(msg);
            return false;
        }
        value = nextValue;
        s->setTestValue(value); // сохраняем измеренное значение в датчике
        dp->addMeasurement(s->getName(), s->getUnit(), value);
    }

    const SensorState& state = s->getState();

    std::ostringstream line;
    line << "Датчик: " << s->getName()
         << " | Значение: " << value << " " << s->getUnit()
         << " | Диапазон: [" << s->getLower() << " ; " << s->getUpper() << "]"
         << " | Состояние: " << state.name();

    std::cout << line.str() << "\n";
    logEvent(line.str());

    if (state.level() != AlarmLevel::NORMAL)
        notifyObservers(state, s);

    return true;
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
        if (!checkSensor(s))
            break; // источник исчерпан — дальше опрашивать нечего
    }

    checkCompressors();

    std::cout << "=== Проверка завершена ===\n";
    logEvent("=== Проверка завершена ===");
}

Sensor* Monitor::getSensorByIndex(int idx)
{
    if (idx >= 0 && idx < static_cast<int>(sensorList.size()))
        return sensorList[idx];
    return nullptr;
}

int Monitor::getSensorCount() const
{
    return static_cast<int>(sensorList.size());
}

const std::vector<std::string>& Monitor::getEvents() const
{
    return m_events;
}
