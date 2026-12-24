/**
 * @file DataSourceStrategy.h
 * @brief Стратегии источников измерений (паттерн Strategy).
 */
#ifndef DATASOURCESTRATEGY_H
#define DATASOURCESTRATEGY_H

#include <fstream>
#include <string>

/**
 * @brief Интерфейс стратегии получения очередного значения.
 */
class DataSourceStrategy
{
public:
    virtual ~DataSourceStrategy() = default;

    /**
     * @brief Получить следующее значение.
     * @param[out] out Значение
     * @param lo Нижняя граница рабочего диапазона (для симуляции)
     * @param hi Верхняя граница рабочего диапазона (для симуляции)
     * @return true при успехе
     */
    virtual bool next(double& out, double lo, double hi) = 0;

    /// @return Название стратегии
    virtual std::string name() const = 0;

    /// @brief Открыть внешний источник (для файловой стратегии)
    virtual bool open(const std::string&) { return false; }

    /// @brief Закрыть внешний источник
    virtual void close() {}
};

/// @brief Псевдослучайная симуляция значений в заданном рабочем диапазоне.
class SimulationStrategy : public DataSourceStrategy
{
public:
    bool next(double& out, double lo, double hi) override;
    std::string name() const override;
};

/// @brief Ручной режим: автоматические значения не выдаются.
class ManualStrategy : public DataSourceStrategy
{
public:
    bool next(double& out, double lo, double hi) override;
    std::string name() const override;
};

/// @brief Последовательное чтение чисел из текстового файла журнала.
class LogFileStrategy : public DataSourceStrategy
{
private:
    std::ifstream m_file; ///< Файл журнала
public:
    bool next(double& out, double lo, double hi) override;
    std::string name() const override;
    bool open(const std::string& path) override;
    void close() override;
};

#endif