#ifndef OPERATOR_H
#define OPERATOR_H

class Monitor;
class Sensor;
class DataProvider;   // 新增前置声明

#include <vector>
#include <string>

class Operator
{
private:
    Monitor* m_monitor;
    std::vector<Sensor*> m_sensorList;
    DataProvider* m_dataProvider;  // 新增成员

public:
    // 新构造：Monitor + DataProvider
    Operator(Monitor* m);

    void runConsoleMenu();
    void loadSensorConfig(const std::string& path);
    void setDataSourceMode(bool simulationMode);
    void calcStatsForHistory();
    void generateReport(const std::string& outFile);

private:
    Monitor* monitorPtr;
};

#endif