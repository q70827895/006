/**
 * @file ConfigLoader.h
 * @brief Загрузка конфигурации датчиков из текстового файла.
 */
#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <vector>
#include <string>
class Sensor;
class Monitor;

/**
 * @brief Загрузчик конфигурации датчиков.
 *
 * Формат строки файла конфигурации: «Название,НижнийПорог,ВерхнийПорог».
 * Поддерживаются типы: Температура, Давление, Расход, Вибрация, Точка росы.
 */
class ConfigLoader {
public:
    /**
     * @brief Загрузить датчики из файла конфигурации.
     * @param filePath Путь к файлу конфигурации (sensor_config.txt)
     * @param[out] sensorList Список, куда добавляются созданные датчики
     * @return true при успешном открытии файла (ошибочные строки пропускаются)
     */
    bool loadFromFile(const std::string& filePath, std::vector<Sensor*>& sensorList);
};

#endif