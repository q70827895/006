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
class SensorState;
class Compressor;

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
    std::vector<Compressor*> compressors_;      ///< Компрессоры установки
    std::vector<Observer*> observers;           ///< Наблюдатели состояний (экран и т.п.)
    std::vector<Subscriber*> eventSubscribers;  ///< Подписчики на события (журнал и др.)
    std::vector<std::string> m_events;          ///< История событий для отчёта

    /**
     * @brief Проверить один датчик: получить значение, вывести его и уведомить наблюдателей.
     * @param s Датчик
     * @return false, если источник измерений исчерпан и проверка должна быть прервана
     */
    bool checkSensor(Sensor* s);

    /**
     * @brief Разослать уведомление о ненормальном состоянии всем наблюдателям.
     * @param state Состояние датчика (паттерн State)
     * @param s Датчик, к которому относится состояние
     */
    void notifyObservers(const SensorState& state, Sensor* s);

public:
    Monitor();

    /**
     * @brief Добавить датчик в список монитора.
     *
     * Датчик с уже существующим названием не добавляется повторно,
     * поэтому повторная загрузка конфигурации не создаёт дубликатов.
     * @param s Датчик (владение не передаётся)
     */
    void addSensor(Sensor* s);

    /// @brief Очистить список датчиков (сами объекты не удаляются)
    void clearSensors();

    /**
     * @brief Добавить компрессор в список монитора.
     * @param c Компрессор (владение не передаётся)
     */
    void addCompressor(Compressor* c);

    /// @brief Число зарегистрированных компрессоров
    int getCompressorCount() const;

    /**
     * @brief Опросить компрессоры: имитировать состояние и записать переходы в события.
     */
    void checkCompressors();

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

    /// @return Накопленные текстовые события монитора
    const std::vector<std::string>& getEvents() const;
};

#endif
