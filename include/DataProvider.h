/**
 * @file DataProvider.h
 * @brief Источник измерений (Singleton + Strategy): симуляция, ручной ввод, журнал.
 */
#ifndef DATAPROVIDER_H
#define DATAPROVIDER_H

#include <ctime>
#include <memory>
#include <string>
#include <vector>

class DataSourceStrategy;

/**
 * @brief Доступный источник измерений.
 */
enum class DataSource
{
    SIMULATION, ///< Генератор псевдослучайных значений (0.0 ... 99.9)
    MANUAL,     ///< Значения, введённые вручную (пункт меню 2)
    LOG_FILE    ///< Чтение значений из файла журнала (journal.txt)
};

/**
 * @brief Запись одного измерения с привязкой к датчику и времени.
 */
struct MeasurementRecord
{
    std::string sensorName; ///< Название датчика
    std::string unit;       ///< Единица измерения
    double value;           ///< Значение
    std::time_t timestamp;  ///< Момент получения значения
};

/**
 * @brief Класс-одиночка (Singleton), поставляющий значения параметров.
 *
 * Внутри используется паттерн Strategy: конкретная стратегия определяет,
 * откуда берётся очередное значение. Все значения накапливаются в истории,
 * а структурированные измерения — в отдельном журнале MeasurementRecord.
 */
class DataProvider
{
private:
    static DataProvider* instance;               ///< Единственный экземпляр
    DataSource source;                           ///< Текущий источник измерений
    std::unique_ptr<DataSourceStrategy> strategy;///< Текущая стратегия (Strategy)
    std::vector<double> history;                 ///< История значений (совместимость)
    std::vector<MeasurementRecord> measurements; ///< История измерений с датчиками и временем

    DataProvider();

public:
    ~DataProvider();
    DataProvider(const DataProvider&) = delete;
    void operator=(const DataProvider&) = delete;

    /// @return Указатель на единственный экземпляр (создаётся при первом вызове)
    static DataProvider* getInstance();

    /**
     * @brief Выбрать источник измерений.
     * @param src Новый источник
     */
    void setSource(DataSource src);

    /// @return Текущий источник измерений
    DataSource getSource() const;

    /// @return Название источника для вывода пользователю
    std::string getSourceName() const;

    /**
     * @brief Совместимость со старым кодом: true — симуляция, false — журнал.
     * @param isSim true — SIMULATION, false — LOG_FILE
     */
    void setSimMode(bool isSim);

    /**
     * @brief Открыть файл журнала для чтения значений.
     * @param path Путь к файлу журнала
     * @return true при успешном открытии
     */
    bool openLogFile(const std::string& path);

    /// @brief Закрыть файл журнала (если открыт)
    void closeLogFile();

    /**
     * @brief Получить следующее значение из источника.
     *
     * Для SIMULATION генерирует случайное значение, для LOG_FILE читает
     * очередное число, для MANUAL возвращает false. Успешно полученное
     * значение добавляется в историю.
     *
     * @param[out] out Полученное значение
     * @return true, если значение получено; false — для MANUAL, при
     *         закрытом файле или исчерпании журнала
     */
    bool tryGetNextValue(double& out);

    /**
     * @brief Старая обёртка над tryGetNextValue().
     * @return Следующее значение или -1 при ошибке чтения
     */
    double getNextValue();

    /**
     * @brief Сохранить значение, введённое вручную, в историю (совместимость).
     * @param val Значение
     */
    void addManualValue(double val);

    /**
     * @brief Сохранить ручное значение как структурированное измерение датчика.
     * @param val Значение
     * @param sensorName Название датчика
     * @param unit Единица измерения
     */
    void addManualMeasurement(double val, const std::string& sensorName,
                              const std::string& unit);

    /**
     * @brief Добавить структурированное измерение (без дублирования в history).
     * @param sensorName Название датчика
     * @param unit Единица измерения
     * @param val Значение
     */
    void addMeasurement(const std::string& sensorName, const std::string& unit, double val);

    /// @return История измерений (только значения)
    const std::vector<double>& getHistory() const;

    /// @return Структурированная история измерений
    const std::vector<MeasurementRecord>& getMeasurements() const;

    /**
     * @brief Получить измерения не раньше заданного момента времени.
     * @param from Нижняя граница времени (0 — без ограничения)
     */
    std::vector<MeasurementRecord> getMeasurementsSince(std::time_t from) const;

    /// @brief Очистить историю значений и структурированных измерений
    void clearHistory();
};

#endif