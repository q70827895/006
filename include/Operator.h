/**
 * @file Operator.h
 * @brief Консольный интерфейс оператора (меню управления установкой).
 */
#ifndef OPERATOR_H
#define OPERATOR_H

class Monitor;
class Sensor;
class DataProvider;

#include <string>
#include <vector>

/**
 * @brief Меню оператора: загрузка конфигурации, ввод значений, проверка
 * порогов, выбор источника измерений, расчёт показателей и отчёт.
 */
class Operator
{
private:
    Monitor* m_monitor;                   ///< Монитор установки
    std::vector<Sensor*> m_sensorList;    ///< (резерв)
    DataProvider* m_dataProvider;         ///< Источник измерений (Singleton)
    double m_intervalMinutes;             ///< Шаг дискретизации для расчётов
    double m_periodMinutes;               ///< Глубина периода (0 — вся история)

    void promptAnalysisWindow();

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

    /// @brief Рассчитать и вывести производные показатели за период
    void calcStatsForHistory();

    /**
     * @brief Сформировать полный отчёт за период.
     * @param outFile Путь к файлу отчёта
     */
    void generateReport(const std::string& outFile);

private:
    Monitor* monitorPtr; ///< (резерв) дублирующий указатель на монитор
};

#endif