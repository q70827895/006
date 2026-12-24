#include "Operator.h"
#include "Compressor.h"
#include "ConfigLoader.h"
#include "DataProvider.h"
#include "Monitor.h"
#include "ReportGenerator.h"
#include "Sensor.h"
#include "StatCalculator.h"
#include <ctime>
#include <iostream>
#include <limits>
#include <memory>

namespace
{
constexpr double kCompressorPowerKw = 75.0; ///< Установленная мощность компрессора, кВт

/// Очистить поток ввода после неудачного чтения числа.
void resetInput()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/// Прочитать целое число; при ошибке возвращает false.
bool readInt(const std::string& prompt, int& out)
{
    std::cout << prompt;
    if (std::cin >> out)
        return true;
    resetInput();
    return false;
}

/// Прочитать вещественное число; при ошибке возвращает false.
bool readDouble(const std::string& prompt, double& out)
{
    std::cout << prompt;
    if (std::cin >> out)
        return true;
    resetInput();
    return false;
}
} // namespace

Operator::Operator(Monitor* m)
    : m_monitor(m),
      m_dataProvider(DataProvider::getInstance()),
      m_intervalMinutes(1.0),
      m_periodMinutes(0.0)
{
    // Два компрессора установки (вариант 6); их состояние опрашивает монитор.
    m_compressors.emplace_back(std::make_unique<Compressor>("№1", "Компрессор-1"));
    m_compressors.emplace_back(std::make_unique<Compressor>("№2", "Компрессор-2"));
    for (const auto& c : m_compressors)
    {
        if (m_monitor)
            m_monitor->addCompressor(c.get());
    }
}

Operator::~Operator() = default;

int Operator::readChoice()
{
    int value = 0;
    if (std::cin >> value)
        return value;

    // Неверный ввод (например, буква) — сбрасываем поток, иначе цикл меню
    // бесконечно повторял бы одну и ту же ошибку.
    resetInput();
    return -1;
}

void Operator::promptAnalysisWindow()
{
    std::string line;

    std::cout << "Шаг дискретизации, мин (по умолчанию 1): ";
    std::getline(std::cin >> std::ws, line);
    if (!line.empty())
    {
        try
        {
            const double v = std::stod(line);
            if (v > 0.0)
                m_intervalMinutes = v;
        }
        catch (...)
        {
        }
    }

    std::cout << "Глубина периода, мин (0 — вся история): ";
    std::getline(std::cin >> std::ws, line);
    if (!line.empty())
    {
        try
        {
            const double v = std::stod(line);
            if (v >= 0.0)
                m_periodMinutes = v;
        }
        catch (...)
        {
        }
    }
}

void Operator::printSensors() const
{
    const int total = m_monitor ? m_monitor->getSensorCount() : 0;
    for (int i = 0; i < total; ++i)
    {
        const Sensor* s = m_monitor->getSensorByIndex(i);
        if (!s)
            continue;

        std::cout << "Датчик: " << s->getName()
                  << " | Значение: " << s->getValue() << " " << s->getUnit()
                  << " | Предупреждение: [" << s->getLowerWarning()
                  << " ; " << s->getUpperWarning() << "]"
                  << " | Авария: [" << s->getLowerAlarm()
                  << " ; " << s->getUpperAlarm() << "]\n";
    }
}

void Operator::setSensorValue()
{
    int idx = 0;
    if (!readInt("Введите номер датчика (начиная с 0): ", idx))
    {
        std::cout << "Ошибка: номер датчика должен быть целым числом.\n";
        return;
    }

    if (!m_monitor || idx < 0 || idx >= m_monitor->getSensorCount())
    {
        std::cout << "Ошибка: неверный номер датчика.\n";
        return;
    }

    double value = 0.0;
    if (!readDouble("Введите тестовое значение: ", value))
    {
        std::cout << "Ошибка: значение должно быть числом.\n";
        return;
    }

    if (Sensor* s = m_monitor->getSensorByIndex(idx))
    {
        s->setTestValue(value);
        m_dataProvider->addManualMeasurement(value, s->getName(), s->getUnit());
        std::cout << "Значение установлено.\n";
    }
}

void Operator::chooseDataSource()
{
    std::cout << "1 - Симуляция (случайные значения)\n";
    std::cout << "2 - Ручной ввод (значения из пункта 2)\n";
    std::cout << "3 - Чтение из файла журнала (journal.txt)\n";

    int mode = 0;
    if (!readInt("Выберите источник: ", mode))
    {
        std::cout << "Ошибка: неверный выбор источника.\n";
        return;
    }
    setDataSourceMode(mode);
}

void Operator::runConsoleMenu()
{
    int choice = -1;
    do
    {
        std::cout << "\n======= ОПЕРАТОР (меню) =======\n";
        std::cout << "1 - Показать все датчики\n";
        std::cout << "2 - Задать тестовое значение датчику\n";
        std::cout << "3 - Проверить пороги (запуск монитора)\n";
        std::cout << "4 - Загрузить конфигурацию датчиков\n";
        std::cout << "5 - Выбрать источник измерений (симуляция / ручной ввод / журнал)\n";
        std::cout << "6 - Рассчитать производные показатели\n";
        std::cout << "7 - Сформировать отчёт\n";
        std::cout << "0 - Выход\n";
        std::cout << "Выберите пункт: ";

        choice = readChoice();

        switch (choice)
        {
        case 0:
            break;
        case 1:
            printSensors();
            break;
        case 2:
            setSensorValue();
            break;
        case 3:
            if (m_monitor)
                m_monitor->checkAllSensor();
            else
                std::cout << "Ошибка: монитор не подключён.\n";
            break;
        case 4:
            loadSensorConfig("sensor_config.txt");
            break;
        case 5:
            chooseDataSource();
            break;
        case 6:
            calcStatsForHistory();
            break;
        case 7:
            generateReport("report.txt");
            break;
        default:
            std::cout << "Ошибка: неизвестный пункт меню.\n";
            break;
        }
    } while (choice != 0);
}

void Operator::loadSensorConfig(const std::string& path)
{
    ConfigLoader loader;
    std::vector<Sensor*> loaded;
    if (!loader.loadFromFile(path, loaded))
        return;

    // Старые датчики заменяются новыми: повторная загрузка не даёт дубликатов.
    m_ownedSensors.clear();
    if (m_monitor)
        m_monitor->clearSensors();

    m_ownedSensors.reserve(loaded.size());
    for (Sensor* s : loaded)
    {
        m_ownedSensors.emplace_back(s); // владение переходит к оператору
        if (m_monitor)
            m_monitor->addSensor(s);
    }

    std::cout << "Конфигурация датчиков загружена успешно. Датчиков: "
              << loaded.size() << "\n";
}

void Operator::setDataSourceMode(int mode)
{
    DataProvider* dp = DataProvider::getInstance();
    switch (mode)
    {
    case 1:
        dp->setSource(DataSource::SIMULATION);
        break;
    case 2:
        dp->setSource(DataSource::MANUAL);
        break;
    case 3:
        dp->setSource(DataSource::LOG_FILE);
        if (!dp->openLogFile("journal.txt"))
        {
            std::cout << "Предупреждение: файл journal.txt не открыт. "
                         "Создайте файл со значениями (одно число в строке).\n";
        }
        break;
    default:
        std::cout << "Ошибка: неверный выбор источника.\n";
        break;
    }
}

void Operator::calcStatsForHistory()
{
    promptAnalysisWindow();

    DataProvider* dp = DataProvider::getInstance();
    const std::time_t now = std::time(nullptr);
    const std::time_t from = (m_periodMinutes > 0.0)
        ? now - static_cast<std::time_t>(m_periodMinutes * 60.0)
        : 0;

    StatCalculator calc;
    const DerivedStatResult res = calc.calculateDerived(
        dp->getMeasurements(), from, now, m_intervalMinutes, kCompressorPowerKw);

    if (res.sampleCount == 0)
    {
        if (!dp->getHistory().empty())
        {
            // Совместимость: если структурированная история пуста, используем старую.
            const StatResult legacy = calc.calculate(dp->getHistory());
            std::cout << "==== Статистические показатели ====\n";
            std::cout << "Минимум: " << legacy.minVal << "\n";
            std::cout << "Максимум: " << legacy.maxVal << "\n";
            std::cout << "Среднее значение: " << legacy.avgVal << "\n";
        }
        else
        {
            std::cout << "Нет измерений за выбранный период. "
                         "Сначала выполните проверку порогов (пункт 3) или задайте значения (пункт 2).\n";
        }
        return;
    }

    std::cout << "==== Производные показатели ====\n";
    std::cout << "Измерений: " << res.sampleCount
              << " | Циклов опроса: " << res.cycleCount << "\n";
    std::cout << "Минимум: " << res.minVal << "\n";
    std::cout << "Максимум: " << res.maxVal << "\n";
    std::cout << "Среднее значение: " << res.avgVal << "\n";
    std::cout << "Средняя производительность: " << res.averageFlow << " м³/мин\n";
    std::cout << "Выработка сжатого воздуха: " << res.integralFlow << " м³\n";
    std::cout << "Наработка: " << res.runtimeHours << " ч\n";
    std::cout << "Энергопотребление: " << res.energyKwh << " кВт·ч\n";
    std::cout << "Энергоёмкость: " << res.energyIntensity << " кВт·ч/м³\n";
}

void Operator::generateReport(const std::string& outFile)
{
    DataProvider* dp = DataProvider::getInstance();
    const std::time_t now = std::time(nullptr);
    const std::time_t from = (m_periodMinutes > 0.0)
        ? now - static_cast<std::time_t>(m_periodMinutes * 60.0)
        : 0;

    ReportGenerator rep;
    const std::vector<std::string> emptyEvents;
    const auto& events = m_monitor ? m_monitor->getEvents() : emptyEvents;

    rep.makeReport(dp->getMeasurements(), events, outFile,
                   m_intervalMinutes, kCompressorPowerKw, from, now);
}
