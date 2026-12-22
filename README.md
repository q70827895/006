# 日志与通知模块（logging-notifications）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

Logger 将带时间戳的事件写入 events.log；ConsoleNotifier 作为 Observer 实现在控制台输出报警信息。

## 包含文件

- `include/Logger.h`
- `include/ConsoleNotifier.h`
- `cpp/Logger.cpp`
- `cpp/ConsoleNotifier.cpp`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
