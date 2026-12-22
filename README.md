# 单元测试模块（unit-tests）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

基于 GoogleTest 1.15.2 的 6 组共 33 个单元测试，覆盖传感器、统计、DataProvider、Monitor、ConfigLoader、报告与日志。

## 包含文件

- `tests/CMakeLists.txt`
- `tests/test_main.cpp`
- `tests/test_sensor.cpp`
- `tests/test_stat.cpp`
- `tests/test_dataprovider.cpp`
- `tests/test_monitor.cpp`
- `tests/test_configloader.cpp`
- `tests/test_report_logger.cpp`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
