# 压缩机站参数采集与监控系统

> 课程《编程技术》学期作业 · 方案 6「压缩机站」（Вариант 6 «Компрессорная станция»）
>
> 仓库地址：<https://github.com/q70827895/006.git>

本项目是一个基于 **C++17** 的控制台应用程序，用于压缩机站运行参数的采集、阈值监控、事件日志记录、统计分析与报告生成。程序支持从配置文件加载传感器、三种测量数据源、正常/故障两级状态判断，并提供 GoogleTest 单元测试、Doxygen 文档和 PlantUML 模型。

---

## 功能特性

- **传感器配置**：从 `sensor_config.txt` 读取传感器名称与上下限阈值，支持温度、压力、流量、振动、露点五种传感器。
- **三种数据源**（`DataProvider` 单例）：
  - `SIMULATION`：以 0.1 为步长生成 0.0–99.9 的伪随机值；
  - `MANUAL`：使用操作员手动输入的测试值；
  - `LOG_FILE`：按顺序读取 `journal.txt` 中的数值，读完即停止检查。
- **阈值监控**：`Monitor` 遍历传感器，判断当前值是否超出 `[下限, 上限]` 范围，并在超限时通知观察者。
- **日志与通知**：
  - `Logger` 将带时间戳的事件写入 `events.log`；
  - `ConsoleNotifier` 在控制台输出报警信息；
  - 同时向控制台打印每次检查的传感器状态。
- **统计与报告**：对历史测量数据计算最小值、最大值、平均值，并生成 `report.txt`。
- **控制台菜单**：提供查看传感器、设置测试值、检查阈值、加载配置、选择数据源、计算统计和生成报告七项功能。
- **工程化支持**：CMake 构建、GoogleTest 模块测试、Doxygen 文档、7 张 UML 图。

---

## 项目结构

```text
006/
├── CMakeLists.txt           CMake 构建脚本（库、应用、测试、文档目标）
├── Doxyfile                 Doxygen 配置文件
├── sensor_config.txt        传感器配置文件（名称,下限,上限）
├── journal.txt              LOG_FILE 模式示例数据（每行一个数值）
├── include/                 类声明与接口（16 个头文件）
├── cpp/                     类实现与程序入口
├── tests/                   GoogleTest 测试（6 组，共 33 个用例）
├── uml/                     PlantUML 源文件及 7 张渲染图
└── README.md
```

### 主要类与职责

| 类 | 职责 |
|---|---|
| `Sensor` | 传感器基类，保存名称、当前值、上下限阈值，提供设值/取值/越限判定 |
| `TempSensor`、`PressureSensor`、`FlowSensor`、`VibrationSensor`、`DewPointSensor` | 五种具体传感器；`PressureSensor` 显式重写基类方法 |
| `ConfigLoader` | 读取 `sensor_config.txt` 并创建传感器对象 |
| `Monitor` | 保存传感器、观察者与订阅者，执行阈值检查并分发事件 |
| `DataProvider` | 单例，管理数据源模式、读取数值并记录历史测量数据 |
| `Observer` / `ConsoleNotifier` | 报警观察者接口及其控制台实现 |
| `Subscriber` / `Logger` | 事件订阅者接口及其文件日志实现 |
| `StatCalculator` | 计算历史数据的最小值、最大值与平均值 |
| `ReportGenerator` | 生成文本统计报告 |
| `Operator` | 控制台菜单与交互逻辑 |
| `main.cpp` | 初始化控制台 UTF-8 编码、装配对象、启动菜单 |

### 设计模式

- **Singleton（单例）**：`DataProvider::getInstance()` 提供唯一的测量数据源与历史记录实例。
- **Observer（观察者）**：通过 `Observer::onAlarm(Sensor*)` 通知报警观察者，通过 `Subscriber::update(const std::string&)` 向日志订阅者广播事件。

---

## 环境要求

- 操作系统：Windows 10/11 x64
- 编译器：支持 C++17 的 MSVC（Visual Studio 2022 或 Build Tools）
- 构建工具：CMake ≥ 3.24、Ninja（随 Visual Studio 安装）
- 测试：首次配置时需联网，通过 CMake `FetchContent` 下载 GoogleTest v1.15.2
- 文档（可选）：Doxygen 1.12+，默认在 `E:/Doxygen` 或环境变量 `DOXYGEN_HOME` 中查找

> 在 Windows 下，请在「Visual Studio 开发者命令行」中执行构建命令；MSVC 已启用 `/utf-8`，程序启动时会将控制台切换到 UTF-8（代码页 65001）。

---

## 构建与运行

```bat
cmake -S . -B out\build\x64-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build out\build\x64-debug
out\build\x64-debug\compressor_app.exe
```

构建过程中，`sensor_config.txt` 和 `journal.txt` 会被复制到构建输出目录，因此建议在 `out\build\x64-debug` 目录下运行程序（或将该目录下的这两个文件复制到可执行文件所在位置）。

### 控制台菜单

```text
======= ОПЕРАТОР (меню) =======
1 - Показать все датчики
2 - Задать тестовое значение датчику
3 - Проверить пороги (запуск монитора)
4 - Загрузить конфигурацию датчиков
5 - Выбрать источник измерений (симуляция / файл журнала)
6 - Рассчитать производные показатели
7 - Сформировать отчёт
0 - Выход
```

推荐操作顺序：

1. 选择 `4`，加载 `sensor_config.txt`；
2. 选择 `5`，输入 `1` 切换为仿真模式（或输入 `2` 手动输入 / `3` 读取 `journal.txt`）；
3. 选择 `3`，执行阈值检查，观察控制台输出与 `events.log`；
4. 选择 `6` 查看历史数据统计，选择 `7` 生成 `report.txt`。

> 手动输入模式：先选择 `5` 输入 `2` 切换到手动输入（或在默认模式下直接选择 `2`），再通过菜单 `2` 设置指定传感器的测试值，最后选择 `3` 检查阈值。

---

## 配置文件

### `sensor_config.txt`

每行一个传感器，格式为：

```text
名称,下限,上限
```

示例：

```text
Температура,0,100
Давление,0,100
Расход,0,100
Вибрация,0,100
Точка росы,0,100
```

支持的名称为：`Температура`（温度）、`Давление`（压力）、`Расход`（流量）、`Вибрация`（振动）、`Точка росы`（露点）。不符合格式或名称未知的行会被跳过。

> 当前示例文件将阈值统一设为 0–100。若按方案 6 的实际工艺参数验收，可改为：
>
> | 参数 | 预警 | 故障 |
> |---|---|---|
> | 压力，MPa | <0.6 或 >0.8 | <0.5 或 >0.9 |
> | 温度，°C | >90 | >110 |
> | 露点，°C | >+5 | >+10 |
> | 振动，mm/s | >4.5 | >7.1 |
>
> 当前程序仅实现上下两个阈值（正常/故障），暂未实现独立的预警阈值。

### `journal.txt`

`LOG_FILE` 模式的数据文件，每行一个浮点数，按顺序读取，例如：

```text
25.4
72.0
12.5
2.1
-3.0
28.7
95.0
15.2
4.8
6.5
105.0
45.0
```

---

## 测试

测试框架为 GoogleTest v1.15.2，共 6 组 33 个用例：

| 测试文件 | 用例数 | 覆盖内容 |
|---|---:|---|
| `tests/test_sensor.cpp` | 5 | 传感器取值、阈值与子类 |
| `tests/test_stat.cpp` | 4 | 最小值/最大值/平均值计算 |
| `tests/test_dataprovider.cpp` | 9 | 单例、三种数据源与历史记录 |
| `tests/test_monitor.cpp` | 7 | 阈值检查、观察者通知、各数据源联动 |
| `tests/test_configloader.cpp` | 4 | 配置文件加载与容错 |
| `tests/test_report_logger.cpp` | 4 | 统计报告与日志时间戳 |
| **合计** | **33** | |

运行方式：

```bat
ctest --test-dir out\build\x64-debug --output-on-failure
```

或直接运行：

```bat
out\build\x64-debug\tests\compressor_tests.exe
```

---

## 生成 Doxygen 文档

确保已安装 Doxygen 并能被 CMake 找到（`PATH`、`E:/Doxygen` 或 `DOXYGEN_HOME`），然后执行：

```bat
cmake --build out\build\x64-debug --target docs
```

文档输出到 `docs/html/index.html`。

---

## UML 模型

`uml/` 目录包含 7 张图，每张图同时提供 PlantUML 源文件（`.puml`）与渲染结果（`.png`）：

| 文件 | 图类型 |
|---|---|
| `uml/01_use_case.*` | 用例图 |
| `uml/02_class.*` | 类图 |
| `uml/03_sequence.*` | 顺序图 |
| `uml/04_state.*` | 状态图 |
| `uml/05_activity.*` | 活动图 |
| `uml/06_component.*` | 组件图 |
| `uml/07_deployment.*` | 部署图 |

---

## 模块分支

除完整工程所在的 `main` 分支外，仓库按功能模块拆分为以下独立分支，每个分支仅包含对应模块的源文件与 `README.md`：

| 分支 | 模块 |
|---|---|
| `sensor` | 传感器基类与五个传感器子类 |
| `data-provider` | DataProvider 单例、数据源与 `journal.txt` |
| `config-loader` | ConfigLoader 与 `sensor_config.txt` |
| `monitor` | Monitor 阈值检查、Observer / Subscriber 接口 |
| `logging-notifications` | Logger 与 ConsoleNotifier |
| `operator-menu` | Operator 控制台菜单与 `main.cpp` |
| `statistics-report` | StatCalculator 与 ReportGenerator |
| `unit-tests` | GoogleTest 测试 |
| `uml-model` | PlantUML 图与 PNG |
| `build-docs` | CMake、Doxyfile、`.gitignore` |

---

## 已知限制与后续改进

- 阈值只区分「正常 / 故障」两态，尚未实现方案 6 要求的「预警」状态及迟滞。
- 配置文件未包含计量单位，阈值仍为示例值 0–100。
- 统计仅包含最小值、最大值、平均值，尚未计算平均产气量、运行时间与能耗。
- 设计模式目前完整实现两种（Singleton、Observer），可进一步引入 Factory Method 创建传感器、Strategy 切换数据源、State 管理报警状态。
- 重复加载配置会重复添加传感器；`ConfigLoader` 仍保留调试输出。
- `Monitor::m_history` 等少量成员当前未使用。

---

## 作者

- 学生：Цяо Куань（乔宽），П-367 班
- 学校：南乌拉尔国立大学（ЮУрГУ）
- 课程：编程技术（Технологии программирования）
- 年份：2026