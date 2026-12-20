#ifndef DATAPROVIDER_H
#define DATAPROVIDER_H

#include <fstream>
#include <string>
#include <vector>

class DataProvider
{
private:
    static DataProvider* instance;
    bool simulationMode;
    std::ifstream logFile;
    std::vector<double> history; // 新增：历史存储

    DataProvider();

public:
    ~DataProvider();
    DataProvider(const DataProvider&) = delete;
    void operator=(const DataProvider&) = delete;

    static DataProvider* getInstance();

    void setSimMode(bool isSim);
    bool openLogFile(const std::string& path);

    // 获取下一个值（原有逻辑）
    double getNextValue();
    // 新增：手动录入一条测量值，存入历史
    void addManualValue(double val);
    // 新增：获取全部历史，供报告计算
    const std::vector<double>& getHistory() const;
    // 新增：清空历史
    void clearHistory();
};

#endif