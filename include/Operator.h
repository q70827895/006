#ifndef OPERATOR_H
#define OPERATOR_H

class Monitor;
class Sensor;

#include <vector>
#include <string>
class Operator
{
private:
    Monitor* m_monitor;
    std::vector<Sensor*> m_sensorList;

public:
   //Operator(Monitor* mon, const std::vector<Sensor*>& list);
    void runConsoleMenu();
    // 4. 加载配置文件
    void loadSensorConfig(const std::string& path);
    // 5. 切换数据源模式
    void setDataSourceMode(bool simulationMode);
    // 6. 统计指标计算
    void calcStatsForHistory();
    // 7. 导出报表
    void generateReport(const std::string& outFile);
        Operator(Monitor* m);   // 这里才对
        // 其他你 Operator 的函数
private:
        Monitor* monitorPtr;
};

#endif
