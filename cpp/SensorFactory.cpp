#include "SensorFactory.h"
#include "TempSensor.h"
#include "PressureSensor.h"
#include "FlowSensor.h"
#include "VibrationSensor.h"
#include "DewPointSensor.h"
#include "Sensor.h"

Sensor* SensorFactory::create(const std::string& name,
                              const SensorThresholds& t,
                              const std::string& unit)
{
    if (name == "Температура")
        return new TempSensor(name, t.lowAlarm, t.lowWarning, t.highWarning, t.highAlarm, unit);

    if (name == "Давление")
        return new PressureSensor(name, t.lowAlarm, t.lowWarning, t.highWarning, t.highAlarm, unit);

    if (name == "Расход")
        return new FlowSensor(name, t.lowAlarm, t.lowWarning, t.highWarning, t.highAlarm, unit);

    if (name == "Вибрация")
        return new VibrationSensor(name, t.lowAlarm, t.lowWarning, t.highWarning, t.highAlarm, unit);

    if (name == "Точка росы")
        return new DewPointSensor(name, t.lowAlarm, t.lowWarning, t.highWarning, t.highAlarm, unit);

    return nullptr;
}

Sensor* SensorFactory::create(const std::string& name, double low, double high)
{
    SensorThresholds t{low, low, high, high};
    return create(name, t, defaultUnitFor(name));
}

std::string SensorFactory::defaultUnitFor(const std::string& name)
{
    if (name == "Температура")
        return "°C";
    if (name == "Давление")
        return "МПа";
    if (name == "Расход")
        return "м³/мин";
    if (name == "Вибрация")
        return "мм/с";
    if (name == "Точка росы")
        return "°C";
    return "";
}