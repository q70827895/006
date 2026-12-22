#include "Operator.h"
#include "Sensor.h"
#include "Monitor.h"
#include "ConfigLoader.h"
#include "DataProvider.h"
#include "StatCalculator.h"
#include "ReportGenerator.h"
#include <ctime>
#include <iostream>
#include <limits>

namespace
{
constexpr double kCompressorPowerKw = 75.0;
}

Operator::Operator(Monitor* m)
    : m_monitor(m),
      m_dataProvider(DataProvider::getInstance()),
      m_intervalMinutes(1.0),
      m_periodMinutes(0.0),
      monitorPtr(m)
{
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
            double v = std::stod(line);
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
            double v = std::stod(line);
            if (v >= 0.0)
                m_periodMinutes = v;
        }
        catch (...)
        {
        }
    }
}

void Operator::runConsoleMenu()
{
    int choice;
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
        std::cin >> choice;

        if (choice == 1)
        {
            int total = m_monitor->getSensorCount();
            for (int i = 0; i < total; ++i)
            {
                Sensor* s = m_monitor->getSensorByIndex(i);
                if (!s) continue;
                std::cout << "Датчик: " << s->getName()
                    << " | Значение: " << s->getValue() << " " << s->getUnit()
                    << " | Предупреждение: [" << s->getLowerWarning()
                    << " ; " << s->getUpperWarning() << "]"
                    << " | Авария: [" << s->getLowerAlarm()
                    << " ; " << s->getUpperAlarm() << "]\n";
            }
        }
        else if (choice == 2)
        {
            int idx;
            double val;
            std::cout << "Введите номер датчика (начиная с 0): ";
            std::cin >> idx;
            int total = m_monitor->getSensorCount();
            if (idx >= 0 && idx < total)
            {
                std::cout << "Введите тестовое значение: ";
                std::cin >> val;
                Sensor* s = m_monitor->getSensorByIndex(idx);
                if (s)
                {
                    s->setTestValue(val);
                    m_dataProvider->addManualMeasurement(val, s->getName(), s->getUnit());
                    std::cout << "Значение установлено.\n";
                }
            }
            else
            {
                std::cout << "Ошибка: неверный номер датчика.\n";
            }
        }
        else if (choice == 3)
        {
            if (m_monitor)
                m_monitor->checkAllSensor();
            else
                std::cout << "Ошибка: монитор не подключён.\n";
        }
        else if (choice == 4)
        {
            loadSensorConfig("sensor_config.txt");
        }
        else if (choice == 5)
        {
            int m;
            std::cout << "1 - Симуляция (случайные значения)\n";
            std::cout << "2 - Ручной ввод (значения из пункта 2)\n";
            std::cout << "3 - Чтение из файла журнала (journal.txt)\n";
            std::cout << "Выберите источник: ";
            std::cin >> m;
            setDataSourceMode(m);
        }
        else if (choice == 6)
        {
            calcStatsForHistory();
        }
        else if (choice == 7)
        {
            generateReport("report.txt");
        }
    } while (choice != 0);
}

void Operator::loadSensorConfig(const std::string& path)
{
    ConfigLoader loader;
    std::vector<Sensor*> tempList;
    bool ok = loader.loadFromFile(path, tempList);
    if (ok)
    {
        for (Sensor* s : tempList)
        {
            m_monitor->addSensor(s);
        }
        std::cout << "Конфигурация датчиков загружена успешно. Датчиков: "
                  << tempList.size() << "\n";
    }
}

void Operator::setDataSourceMode(int mode)
{
    DataProvider* dp = DataProvider::getInstance();
    if (mode == 1)
    {
        dp->setSource(DataSource::SIMULATION);
    }
    else if (mode == 2)
    {
        dp->setSource(DataSource::MANUAL);
    }
    else if (mode == 3)
    {
        dp->setSource(DataSource::LOG_FILE);
        if (!dp->openLogFile("journal.txt"))
        {
            std::cout << "Предупреждение: файл journal.txt не открыт. "
                         "Создайте файл со значениями (одно число в строке).\n";
        }
    }
    else
    {
        std::cout << "Ошибка: неверный выбор источника.\n";
    }
}

void Operator::calcStatsForHistory()
{
    promptAnalysisWindow();

    DataProvider* dp = DataProvider::getInstance();
    const auto& all = dp->getMeasurements();
    const std::time_t now = std::time(nullptr);
    const std::time_t from = (m_periodMinutes > 0.0)
        ? now - static_cast<std::time_t>(m_periodMinutes * 60.0)
        : 0;

    StatCalculator calc;
    DerivedStatResult res = calc.calculateDerived(
        all, from, now, m_intervalMinutes, kCompressorPowerKw);

    if (res.sampleCount == 0)
    {
        if (!dp->getHistory().empty())
        {
            // Совместимость: если структурированная история пуста, используем старую.
            StatResult legacy = calc.calculate(dp->getHistory());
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