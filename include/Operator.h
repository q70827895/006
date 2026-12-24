/**
 * @file Operator.h
 * @brief Консольный интерфейс оператора (меню управления установкой).
 */
#ifndef OPERATOR_H
#define OPERATOR_H

#include <memory>
#include <string>
#include <vector>

class Monitor;
class Sensor;
class DataProvider;
class Compressor;

/**
 * @brief Меню оператора: загрузка конфигурации, ввод значений, проверка
 * порогов, выбор источника измерений, расчёт показателей и отчёт.
 */
class Operator
{
private:
    Monitor* m_monitor;                                  ///< Монитор установки
    DataProvider* m_dataProvider;                        ///< Источник измерений (Singleton)
    std::vector<std::unique_ptr<Sensor>> m_ownedSensors;  ///< Датчики, созданные из конфигурации
    std::vector<std::unique_ptr<Compressor>> m_compressors; ///< Компрессоры установки
    double m_intervalMinutes;                            ///< Шаг дискретизации для расчётов
    double m_periodMinutes;                              ///< Глубина периода (0 — вся история)

    void promptAnalysisWindow();

    /// @brief Прочитать пункт меню, не зацикливаясь на неверном вводе
    static int readChoice();

    /// @brief Пункт 1: вывести список датчиков с порогами
    void printSensors() const;

    /// @brief Пункт 2: задать тестовое (ручное) значение выбранному датчику
    void setSensorValue();

    /// @brief Пункт 5: выбрать источник измерений
    void chooseDataSource();

public:
    /**
     * @brief Конструктор.
     * @param m Указатель на монитор
     */
    explicit Operator(Monitor* m);

    ~Operator();

    Operator(const Operator&) = delete;
    Operator& operator=(const Operator&) = delete;

    /// @brief Запустить главный цикл консольного меню
    void runConsoleMenu();

    /**
     * @brief Загрузить конфигурацию датчиков и добавить их в монитор.
     *
     * Датчики, загруженные ранее, заменяются новыми, поэтому повторная
     * загрузка конфигурации не создаёт дубликатов.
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
};

#endif
