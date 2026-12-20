#include <iostream>
#include <vector>
#include "Monitor.h"
#include "ConsoleNotifier.h"
#include "Operator.h"
#include "TempSensor.h"
#include "PressureSensor.h"
#include "FlowSensor.h"
#include "VibrationSensor.h"
#include "DewPointSensor.h"
#include "windows.h"
#include "ConfigLoader.h"
#include "DataProvider.h"

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Monitor* monitor = new Monitor();
    ConsoleNotifier* notifier = new ConsoleNotifier();
    monitor->addObserver(notifier);

    std::vector<Sensor*> sensors;
    ConfigLoader loader;

    // 获取数据提供器单例
    //DataProvider* dp = DataProvider::getInstance();

    // 把 monitor + DataProvider 传给 Operator
    Operator op(monitor);
    op.runConsoleMenu();

    // 释放传感器
    for (auto* s : sensors)
        delete s;

    delete monitor;
    delete notifier;

    return 0;
}