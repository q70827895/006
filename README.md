# 配置加载模块（config-loader）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

ConfigLoader 按行解析 sensor_config.txt（格式“名称,下限,上限”），根据名称创建对应传感器并设置阈值。

## 包含文件

- `include/ConfigLoader.h`
- `cpp/ConfigLoader.cpp`
- `sensor_config.txt`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
