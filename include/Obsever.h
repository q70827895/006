#ifndef OBSERVER_H
#define OBSERVER_H

class Sensor;
class Observer
{
public:
    virtual void onAlarm(Sensor* s) = 0;
    virtual ~Observer() = default;
};
#endif
