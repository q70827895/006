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
#include"ConfigLoader.h"
int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    // Создаём монитор и наблюдателя
    Monitor* monitor = new Monitor();
    ConsoleNotifier* notifier = new ConsoleNotifier();
    monitor->addObserver(notifier);

   
    std::vector<Sensor*> sensors;
    ConfigLoader loader;
   
   
    Operator op(monitor);
    op.runConsoleMenu();

    // Очистка памяти
    for (auto* s : sensors) delete s;
    delete monitor;
    delete notifier;

    return 0;
}
