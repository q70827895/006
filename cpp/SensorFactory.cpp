#include "SensorFactory.h"
#include "DewPointSensor.h"
#include "FlowSensor.h"
#include "PressureSensor.h"
#include "Sensor.h"
#include "TempSensor.h"
#include "VibrationSensor.h"

namespace
{
/// Сигнатура конструктора конкретного датчика.
using SensorCreator = Sensor* (*)(const std::string&, const SensorThresholds&, const std::string&);

/**
 * @brief Описание одного поддерживаемого типа датчика.
 *
 * Таблица ниже заменяет две цепочки if/else: имя, единица измерения по
 * умолчанию и способ создания собраны в одной строке, поэтому новый тип
 * датчика добавляется в одном месте.
 */
struct SensorKind
{
    const char* name;   ///< Имя параметра в конфигурации
    const char* unit;   ///< Единица измерения по умолчанию
    SensorCreator create; ///< Фабричная функция
};

template <class SensorType>
Sensor* makeSensor(const std::string& name, const SensorThresholds& t, const std::string& unit)
{
    return new SensorType(name, t.lowAlarm, t.lowWarning, t.highWarning, t.highAlarm, unit);
}

const SensorKind kSensorKinds[] = {
    {"Температура", "°C", &makeSensor<TempSensor>},
    {"Давление", "МПа", &makeSensor<PressureSensor>},
    {"Расход", "м³/мин", &makeSensor<FlowSensor>},
    {"Вибрация", "мм/с", &makeSensor<VibrationSensor>},
    {"Точка росы", "°C", &makeSensor<DewPointSensor>},
};

/// Найти описание типа датчика по имени; nullptr — тип неизвестен.
const SensorKind* findKind(const std::string& name)
{
    for (const SensorKind& kind : kSensorKinds)
    {
        if (name == kind.name)
            return &kind;
    }
    return nullptr;
}
} // namespace

Sensor* SensorFactory::create(const std::string& name,
                              const SensorThresholds& t,
                              const std::string& unit)
{
    const SensorKind* kind = findKind(name);
    return kind ? kind->create(name, t, unit) : nullptr;
}

Sensor* SensorFactory::create(const std::string& name, double low, double high)
{
    const SensorThresholds t{low, low, high, high};
    return create(name, t, defaultUnitFor(name));
}

std::string SensorFactory::defaultUnitFor(const std::string& name)
{
    const SensorKind* kind = findKind(name);
    return kind ? std::string(kind->unit) : std::string();
}
