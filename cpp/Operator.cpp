#include "Operator.h"
#include "Sensor.h"
#include "Monitor.h"
#include "ConfigLoader.h"
#include "DataProvider.h"
#include "StatCalculator.h"
#include "ReportGenerator.h"
#include <iostream>

Operator::Operator(Monitor* m)
    : m_monitor(m)
{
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
                    << " | Значение: " << s->getValue()
                    << " | Нижний порог: " << s->getLowerThreshold()
                    << " | Верхний порог: " << s->getUpperThreshold() << "\n";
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
                    DataProvider* dp = DataProvider::getInstance();
                    dp->addManualValue(val);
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
        std::cout << "Конфигурация датчиков загружена успешно.\n";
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
    StatCalculator calc;
    DataProvider* dp = DataProvider::getInstance();
    auto history = dp->getHistory();
    StatResult res = calc.calculate(history);
    std::cout << "==== Статистические показатели ====\n";
    std::cout << "Минимум: " << res.minVal << "\n";
    std::cout << "Максимум: " << res.maxVal << "\n";
    std::cout << "Среднее значение: " << res.avgVal << "\n";
}

void Operator::generateReport(const std::string& outFile)
{
    ReportGenerator rep;
    DataProvider* dp = DataProvider::getInstance();
    auto history = dp->getHistory();
    rep.makeReport(history, outFile);
}