/**
 * @file Compressor.h
 * @brief Состояние компрессора установки (вариант 6).
 */
#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <random>
#include <string>

/**
 * @brief Состояние компрессора.
 */
enum class CompressorState
{
    STOPPED, ///< Остановлен
    RUNNING, ///< Работает
    ALARM    ///< Авария
};

/**
 * @brief Компрессор: идентификатор, имя и текущее состояние.
 *
 * В отличие от датчика с непрерывным значением, компрессор описывается
 * дискретным состоянием; переходы между состояниями фиксируются как события.
 */
class Compressor
{
public:
    /**
     * @brief Конструктор.
     * @param id_ Номер/идентификатор компрессора
     * @param name_ Имя компрессора
     */
    Compressor(std::string id_, std::string name_);

    /// @return Идентификатор компрессора
    const std::string& getId() const { return id_; }

    /// @return Имя компрессора
    const std::string& getName() const { return name_; }

    /// @return Текущее состояние
    CompressorState state() const { return state_; }

    /// @brief Установить состояние напрямую (ручной режим / тест).
    void setState(CompressorState s);

    /// @brief Русское название текущего состояния.
    std::string stateNameRu() const;

    /// @brief Китайское название текущего состояния.
    std::string stateNameCn() const;

    /**
     * @brief Имитация состояния компрессора по генератору случайных чисел.
     * @param rng Генератор случайных чисел
     * @return true, если состояние изменилось после выборки
     *
     * Распределение: в основном компрессор работает, с небольшой вероятностью
     * останавливается или уходит в аварию.
     */
    bool sample(std::mt19937& rng);

private:
    std::string id_;              ///< Номер/идентификатор
    std::string name_;            ///< Имя
    CompressorState state_ = CompressorState::STOPPED; ///< Текущее состояние
};

#endif // COMPRESSOR_H
