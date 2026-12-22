/**
 * @file Operator.h
 * @brief Консольный интерфейс оператора (меню управления установкой).
 */
#ifndef OPERATOR_H
#define OPERATOR_H

class Monitor;
class Sensor;
class DataProvider;   // предварительное объявление

#include <vector>
#include <string>

/**
 * @brief Меню оператора: загрузка конфигурации, ввод значений, проверка
 * порогов, выбор источника измерений, расчёт показателей и отчёт.
 */
class Operator
{
private:
    Monitor* m_monitor;                   ///< Монитор установки
    std::vector<Sensor*> m_sensorList;    ///< (резерв)
    DataProvider* m_dataProvider;         ///< (резерв)

public:
    /**
     * @brief Конструктор.
     * @param m Указатель на монитор
     */
    Operator(Monitor* m);

    /// @brief Запустить главный цикл консольного меню
    void runConsoleMenu();

    /**
     * @brief Загрузить конфигурацию датчиков и добавить их в монитор.
     * @param path Путь к файлу конфигурации
     */
    void loadSensorConfig(const std::string& path);

    /**
     * @brief Выбрать источник измерений.
     * @param mode 1 — симуляция, 2 — ручной ввод, 3 — файл журнала
     */
    void setDataSourceMode(int mode);

    /// @brief Рассчитать и вывести статистику по истории измерений
    void calcStatsForHistory();

    /**
     * @brief Сформировать отчёт по истории измерений.
     * @param outFile Путь к файлу отчёта
     */
    void generateReport(const std::string& outFile);

private:
    Monitor* monitorPtr; ///< (резерв) дублирующий указатель на монитор
};

#endif