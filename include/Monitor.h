/**
 * @file Monitor.h
 * @brief Монитор: опрос датчиков, проверка порогов и рассылка событий.
 */
#ifndef MONITOR_H
#define MONITOR_H
#include <string>
#include <vector>

class Sensor;
class Observer;
class Subscriber;

/**
 * @brief Ядро системы мониторинга.
 *
 * Хранит список датчиков, наблюдателей (аварийные и предупредительные
 * уведомления, паттерн Observer) и подписчиков на события (журнал).
 * Состояние датчика определяется объектом SensorState (паттерн State).
 */
class Monitor
{
private:
    std::vector<Sensor*> sensorList;            ///< Датчики установки
    std::vector<Observer*> observers;           ///< Наблюдатели состояний (экран и т.п.)
    std::vector<Subscriber*> eventSubscribers;  ///< Подписчики на события (журнал и др.)
    std::vector<double> m_history;              ///< (резерв) история измерений
    std::vector<std::string> m_events;          ///< История событий для отчёта

public:
    Monitor();

    /**
     * @brief Добавить датчик в список монитора.
     * @param s Датчик (владение не передаётся)
     */
    void addSensor(Sensor* s);

    /**
     * @brief Зарегистрировать наблюдателя состояний.
     * @param obs Наблюдатель
     */
    void addObserver(Observer* obs);

    /**
     * @brief Зарегистрировать подписчика на текстовые события (журнал).
     * @param sub Подписчик (например, Logger)
     */
    void addEventSubscriber(Subscriber* sub);

    /**
     * @brief Запустить проверку порогов по всем датчикам.
     *
     * В режимах SIMULATION и LOG_FILE значения берутся из DataProvider,
     * в режиме MANUAL используются значения, заданные через меню оператора.
     * Состояние определяется как НОРМА / ПРЕДУПРЕЖДЕНИЕ / АВАРИЯ.
     * Результат по каждому датчику выводится в консоль и в журнал.
     */
    void checkAllSensor();

    /**
     * @brief Отправить текстовое событие всем подписчикам и сохранить его.
     * @param message Текст события
     */
    void logEvent(const std::string& message);

    /// @return Количество датчиков
    int getSensorCount() const;

    /**
     * @brief Получить датчик по индексу.
     * @param idx Индекс датчика в списке
     * @return Указатель на датчик или nullptr при неверном индексе
     */
    Sensor* getSensorByIndex(int idx);

    /// @return Копия (резервного) массива истории измерений
    std::vector<double> getHistoryData() const;

    /// @return Накопленные текстовые события монитора
    const std::vector<std::string>& getEvents() const;
};

#endif