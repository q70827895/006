# 数据源模块（data-provider）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

DataProvider 单例：提供 SIMULATION（伪随机仿真）、MANUAL（手动输入）、LOG_FILE（读取 journal.txt）三种测量源，并保存历史测量数据。

## 包含文件

- `include/DataProvider.h`
- `cpp/DataProvider.cpp`
- `journal.txt`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
