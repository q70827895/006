/**
 * @file Obsever.h
 * @brief Интерфейс наблюдателя (паттерн Observer) для аварийных событий.
 */
#ifndef OBSERVER_H
#define OBSERVER_H

class Sensor;

/**
 * @brief Интерфейс наблюдателя: получает уведомление при аварии датчика.
 */
class Observer
{
public:
    /**
     * @brief Вызван монитором при выходе значения датчика за допустимый диапазон.
     * @param s Датчик, вызвавший тревогу
     */
    virtual void onAlarm(Sensor* s) = 0;

    virtual ~Observer() = default;
};
#endif