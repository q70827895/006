#include "Sensor.h"
#include "Obsever.h"
#include <iostream>
#include <string>   

class ConsoleNotifier : public Observer
{
public:
    void onAlarm(Sensor* s) override
    {
        std::cout << "\n!!! ALARM !!! Sensor !!! " << s->getName()
            << " | Value out of range. Current value = "
            << s->getValue() << "\n";
    }
};
