/**
 * @file Observer.h
 * @brief Интерфейс наблюдателя (паттерн Observer) для событий датчиков.
 */
#ifndef OBSERVER_H
#define OBSERVER_H

class Sensor;

/**
 * @brief Интерфейс наблюдателя: получает предупреждения и аварии датчиков.
 */
class Observer
{
public:
    /**
     * @brief Вызван монитором при выходе значения датчика за аварийный порог.
     * @param s Датчик, вызвавший тревогу
     */
    virtual void onAlarm(Sensor* s) = 0;

    /**
     * @brief Вызван монитором при выходе значения за предупредительный порог.
     *
     * По умолчанию ничего не делает, чтобы существующие наблюдатели,
     * реагирующие только на аварии, продолжали работать.
     * @param s Датчик, вышедший в предупредительную зону
     */
    virtual void onWarning(Sensor*) {}

    virtual ~Observer() = default;
};
#endif
