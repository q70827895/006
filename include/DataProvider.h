#ifndef DATAPROVIDER_H
#define DATAPROVIDER_H

#include <string>
#include <fstream>

class DataProvider
{
public:
    static DataProvider* getInstance();
    void setSimMode(bool isSim);
    double getNextValue();
    bool openLogFile(const std::string& path);

private:
    DataProvider();
    ~DataProvider();
    static DataProvider* instance;
    bool simulationMode;
    std::ifstream logFile;
};

#endif
