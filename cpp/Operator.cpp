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
        std::cout << "5 - Выбрать источник измерений (симуляция / файл журнала)\n";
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
            std::cout << "1 - Симуляция, 2 - Чтение журнала: ";
            std::cin >> m;
            setDataSourceMode(m == 1);
        }
        else if (choice == 6)
        {
            calcStatsForHistory();
        }
        else if (choice == 7)
        {
            generateReport("report.txt");
        }
    }
        while (choice != 0);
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

    void Operator::setDataSourceMode(bool simulationMode)
    {
        DataProvider* dp = DataProvider::getInstance();
        dp->setSimMode(simulationMode);
        if (!simulationMode)
        {
            dp->openLogFile("log.txt");
        }
    }

    void Operator::calcStatsForHistory()
    {
        if (!m_monitor)
        {
            std::cout << "Ошибка: монитор не подключён.\n";
            return;
        }
        StatCalculator calc;
        auto history = m_monitor->getHistoryData();
        StatResult res = calc.calculate(history);
        std::cout << "==== Статистические показатели ====\n";
        std::cout << "Минимум: " << res.minVal << "\n";
        std::cout << "Максимум: " << res.maxVal << "\n";
        std::cout << "Среднее значение: " << res.avgVal << "\n";
    }

    void Operator::generateReport(const std::string& outFile)
    {
        if (!m_monitor)
        {
            std::cout << "Ошибка: монитор не подключён.\n";
            return;
        }
        ReportGenerator rep;
        auto history = m_monitor->getHistoryData();
        rep.makeReport(history, outFile);
    }
