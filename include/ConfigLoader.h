#ifndef CONFIGLOADER_H
#define CONFIGLOADER_H

#include <vector>
#include <string>
class Sensor;
class Monitor;

class ConfigLoader {
public:
    bool loadFromFile(const std::string& filePath, std::vector<Sensor*>& sensorList);
 
};

#endif