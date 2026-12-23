/**
 * @file SensorFactory.h
 * @brief Фабрика датчиков (паттерн Factory Method).
 */
#ifndef SENSORFACTORY_H
#define SENSORFACTORY_H

#include <string>

class Sensor;

/**
 * @brief Набор порогов датчика.
 */
struct SensorThresholds
{
    double lowAlarm;    ///< Нижний аварийный порог
    double lowWarning;  ///< Нижний предупредительный порог
    double highWarning; ///< Верхний предупредительный порог
    double highAlarm;   ///< Верхний аварийный порог
};

/**
 * @brief Фабрика создания конкретных датчиков по имени параметра.
 *
 * Централизует выбор класса-наследника Sensor и избавляет ConfigLoader
 * от цепочки if/else. Новый тип датчика добавляется в одном месте.
 */
class SensorFactory
{
public:
    /**
     * @brief Создать датчик с четырьмя порогами и единицей измерения.
     * @return Новый объект или nullptr для неизвестного имени
     */
    static Sensor* create(const std::string& name,
                          const SensorThresholds& thresholds,
                          const std::string& unit);

    /**
     * @brief Совместимый вариант создания датчика с двумя порогами.
     */
    static Sensor* create(const std::string& name, double low, double high);

    /// @return Единица измерения по умолчанию для известного имени датчика
    static std::string defaultUnitFor(const std::string& name);
};

#endif