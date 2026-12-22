# 监控与阈值检查模块（monitor）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

Monitor 保存传感器、观察者与订阅者列表，从 DataProvider 取值并执行阈值检查，广播事件与报警；包含 Observer（Obsever.h）和 Subscriber 接口。

## 包含文件

- `include/Monitor.h`
- `include/Obsever.h`
- `include/Subscriber.h`
- `cpp/Monitor.cpp`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
