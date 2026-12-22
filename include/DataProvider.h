/**
 * @file DataProvider.h
 * @brief Источник измерений (Singleton): симуляция, ручной ввод, журнал.
 */
#ifndef DATAPROVIDER_H
#define DATAPROVIDER_H

#include <fstream>
#include <string>
#include <vector>

/**
 * @brief Источник измерений.
 */
enum class DataSource
{
    SIMULATION, ///< Генератор псевдослучайных значений (0.0 ... 99.9)
    MANUAL,     ///< Значения, введённые вручную (пункт меню 2)
    LOG_FILE    ///< Чтение значений из файла журнала (journal.txt)
};

/**
 * @brief Класс-одиночка (Singleton), поставляющий значения параметров.
 *
 * В зависимости от выбранного источника (DataSource) выдаёт:
 * - случайные значения (режим симуляции);
 * - значения, заданные оператором вручную;
 * - числа из файла журнала (по одному на строку).
 * Все полученные значения накапливаются в истории измерений.
 */
class DataProvider
{
private:
    static DataProvider* instance; ///< Единственный экземпляр
    DataSource source;             ///< Текущий источник измерений
    std::ifstream logFile;         ///< Открытый файл журнала (для LOG_FILE)
    std::vector<double> history;   ///< История измерений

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
     * @brief Сохранить значение, введённое вручную, в историю.
     * @param val Значение
     */
    void addManualValue(double val);

    /// @return История измерений
    const std::vector<double>& getHistory() const;

    /// @brief Очистить историю измерений
    void clearHistory();
};

#endif