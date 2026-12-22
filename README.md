# 传感器模块（sensor）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

定义传感器基类 Sensor（名称、数值、上下限阈值、越限判定）及五种具体传感器（温度、压力、流量、振动、露点）。PressureSensor 显式重写设值、取值与越限判定方法。

## 包含文件

- `include/Sensor.h`
- `include/TempSensor.h`
- `include/PressureSensor.h`
- `include/FlowSensor.h`
- `include/VibrationSensor.h`
- `include/DewPointSensor.h`
- `cpp/Sensor.cpp`
- `cpp/TempSensor.cpp`
- `cpp/PressureSensor.cpp`
- `cpp/FlowSensor.cpp`
- `cpp/VibrationSensor.cpp`
- `cpp/DewPointSensor.cpp`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
