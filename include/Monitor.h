#ifndef MONITOR_H
#define MONITOR_H
#include <string>
#include <vector>

class Sensor;
class Observer;

class Monitor
{
private:
    std::vector<Sensor*> sensorList;
    std::vector<Observer*> observers;

public:
    Monitor();
    void addSensor(Sensor* s);
    void addObserver(Observer* obs);
    void checkAllSensor();

    int getSensorCount() const;
    Sensor* getSensorByIndex(int idx);
public:
    // ...你已有的函数
    std::vector<double> getHistoryData() const;

private:
    std::vector<double> m_history;   // 存放历史测量值
    // 其他你原本的成员：传感器列表、观察者等
};


#endif
