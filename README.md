# 压缩机站参数采集与监控系统

> 课程《编程技术》学期作业 · 方案 6「压缩机站」（Вариант 6 «Компрессорная станция»）
>
> 仓库地址：<https://github.com/q70827895/006.git>

本项目是一个基于 **C++17** 的控制台应用程序，用于压缩机站运行参数的采集、阈值监控、事件日志记录、统计分析与报告生成。程序支持从配置文件加载带单位的传感器、三种测量数据源、正常/预警/故障三级状态判断，并提供 GoogleTest 单元测试、Doxygen 文档和 PlantUML 模型。

---

## 功能特性

- **传感器配置**：从 `sensor_config.txt` 读取传感器名称、计量单位、预警阈值和故障阈值，支持温度、压力、流量、振动、露点五种传感器；同时兼容旧的 `名称,下限,上限` 三列格式。
- **三种数据源**（`DataProvider` 单例 + Strategy 策略）：
  - `SIMULATION`：按各传感器的物理工作区间生成均匀分布的伪随机值（压力 0.45–0.95 МПа、温度 70–115 °C、露点 -10–12 °C、振动 3.0–7.5 мм/с、流量 5–12 м³/мин）；
  - `MANUAL`：使用操作员手动输入的测试值；
  - `LOG_FILE`：按顺序读取 `journal.txt` 中的数值，读完即停止检查。
- **三级阈值监控**：`Sensor` 保存四个阈值（下故障、下预警、上预警、上故障），`Monitor` 输出 `НОРМА` / `ПРЕДУПРЕЖДЕНИЕ` / `АВАРИЯ` 三态并通知观察者。
- **日志与通知**：
  - `Logger` 将带时间戳的事件写入 `events.log`；
  - `ConsoleNotifier` 在控制台输出预警与故障信息；
  - `Monitor` 同时保存事件历史，供报告引用。
- **派生指标**：对带传感器名、单位和时间戳的测量历史按时间区间统计，计算平均产气量（м³/мин）、积分流量/压缩空气产量（м³）、运行时间（ч）、能耗（кВт·ч）和能耗强度（кВт·ч/м³）。
- **完整报告**：生成 `report.txt`，包含区间统计、派生指标以及压缩机事件。
- **控制台菜单**：查看传感器、设置测试值、检查阈值、加载配置、选择数据源、计算派生指标和生成报告七项功能。
- **工程化支持**：CMake 构建、45 个 GoogleTest 用例、Doxygen 文档、7 张 UML 图。

---

## 项目结构

```text
006/
├── CMakeLists.txt           CMake 构建脚本（库、应用、测试、文档目标）
├── Doxyfile                 Doxygen 配置文件
├── GIT_WORKFLOW.md          Git 分支、Pull Request 与冲突处理流程
├── sensor_config.txt        传感器配置文件（名称,单位,四阈值）
├── journal.txt              LOG_FILE 模式示例数据（每行一个数值）
├── include/                 类声明与接口
├── cpp/                     类实现与程序入口
├── tests/                   GoogleTest 测试（7 组，共 45 个用例）
├── uml/                     PlantUML 源文件及 7 张渲染图
└── README.md
```

### 主要类与职责

| 类 | 职责 |
|---|---|
| `Sensor` / `SensorState` | 传感器基类；保存四个阈值和单位，通过 State 对象区分正常、预警、故障三态 |
| `SensorFactory` | Factory Method：按配置名称集中创建五种传感器，并解析默认单位 |
| `TempSensor`、`PressureSensor`、`FlowSensor`、`VibrationSensor`、`DewPointSensor` | 五种具体传感器；仅定义参数含义与工作区间，阈值与判定逻辑继承自 `Sensor` |
| `Compressor` | 压缩机实体：运行/停止/报警三态，状态转换写入事件日志与报告 |
| `ConfigLoader` | 读取带单位和四阈值的配置，兼容旧三列格式、BOM、注释行 |
| `Monitor` | 保存传感器、观察者与订阅者，执行三态阈值检查并分发预警/故障事件 |
| `DataSourceStrategy` | Strategy：`SimulationStrategy`、`ManualStrategy`、`LogFileStrategy` |
| `DataProvider` | 单例，管理数据源策略、读取数值并记录历史与结构化测量 |
| `Observer` / `ConsoleNotifier` | 预警/故障观察者接口及其控制台实现 |
| `Subscriber` / `Logger` | 事件订阅者接口及其文件日志实现 |
| `StatCalculator` | 计算基础统计以及平均产气量、积分流量、运行时间、能耗、能耗强度 |
| `ReportGenerator` | 生成简化统计报告或包含事件与产气量的完整报告 |
| `Operator` | 控制台菜单与交互逻辑，支持选择统计时间区间和采样步长 |
| `main.cpp` | 初始化控制台 UTF-8 编码、装配对象、启动菜单 |

### 设计模式

- **Singleton（单例）**：`DataProvider::getInstance()` 提供唯一的测量数据源与历史记录实例。
- **Observer（观察者）**：`Observer` 接口接收 `onWarning` / `onAlarm` 通知；`Subscriber` / `Logger` 接收文本事件。
- **Factory Method（工厂方法）**：`SensorFactory::create()` 根据名称创建具体传感器，集中管理类型映射和单位。
- **Strategy（策略）**：`DataSourceStrategy` 将仿真、手动输入、日志文件读取封装为可替换策略，由 `DataProvider` 持有。
- **State（状态）**：`NormalState`、`WarningState`、`AlarmState` 分别封装三态的名称和通知行为，由 `Sensor::getState()` 返回。

---

## 环境要求

- 操作系统：Windows 10/11 x64
- 编译器：支持 C++17 的 MSVC（Visual Studio 2022 或 Build Tools）
- 构建工具：CMake ≥ 3.24、Ninja（随 Visual Studio 安装）
- 测试：首次配置时需联网，通过 CMake `FetchContent` 下载 GoogleTest v1.15.2
- 文档（可选）：Doxygen 1.12+，默认在 `E:/Doxygen` 或环境变量 `DOXYGEN_HOME` 中查找

> 在 Windows 下，请在「Visual Studio 开发者命令行」中执行构建命令；MSVC 已启用 `/utf-8`，程序启动时会将控制台切换到 UTF-8（代码页 65001）。
> 同时编译选项启用了 `/W4 /permissive-`（经 `compressor_core` 的 PUBLIC 属性传递给应用与测试），当前工程在其下**零警告**通过；GoogleTest 等外部依赖不受该选项影响。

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
5 - Выбрать источник измерений (симуляция / ручной ввод / журнал)
6 - Рассчитать производные показатели
7 - Сформировать отчёт
0 - Выход
```

推荐操作顺序：

1. 选择 `4`，加载 `sensor_config.txt`；
2. 选择 `5`，输入 `1` 切换为仿真模式（或 `2` 手动输入 / `3` 读取 `journal.txt`）；
3. 选择 `3`，执行阈值检查，观察控制台输出与 `events.log`；
4. 选择 `6`，按提示输入采样步长（分钟）和统计周期（0 表示全部历史），查看派生指标；
5. 选择 `7`，生成 `report.txt`。

> 手动输入模式：先选择 `5` 输入 `2` 切换到手动输入，再通过菜单 `2` 设置指定传感器的测试值，最后选择 `3` 检查阈值。
>
> 派生指标计算中的额定功率暂按 75 кВт 估算；该值在 `Operator.cpp` 的 `kCompressorPowerKw` 中集中定义，可按实际压缩机参数调整。

---

## 配置文件

### `sensor_config.txt`

新格式每行一个传感器，共 6 列：

```text
名称,单位,下故障阈值,下预警阈值,上预警阈值,上故障阈值
```

`-` 表示该端口阈值不存在（程序内部使用 `-inf` / `+inf`）。示例：

```text
# Вариант 6. Компрессорная станция
Давление,МПа,0.5,0.6,0.8,0.9
Температура,°C,-,-,90,110
Расход,м³/мин,-,-,-,-
Вибрация,мм/с,-,-,4.5,7.1
Точка росы,°C,-,-,5,10
```

状态判定规则：

- 值 `< 下故障` 或 `> 上故障` → `АВАРИЯ`；
- 值 `< 下预警` 或 `> 上预警`（但未达到故障）→ `ПРЕДУПРЕЖДЕНИЕ`；
- 其余 → `НОРМА`。

旧的 `名称,下限,上限` 格式仍可加载，此时上下限同时作为预警阈值和故障阈值。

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

测试框架为 GoogleTest v1.15.2，共 7 组 45 个用例：

| 测试文件 | 用例数 | 覆盖内容 |
|---|---:|---|
| `tests/test_sensor.cpp` | 7 | 传感器取值、四阈值三态、子类与工厂 |
| `tests/test_stat.cpp` | 5 | 基础统计、区间过滤与派生指标 |
| `tests/test_dataprovider.cpp` | 10 | 单例、三种数据源、历史与结构化测量 |
| `tests/test_monitor.cpp` | 9 | 三态检查、观察者通知、各数据源联动 |
| `tests/test_configloader.cpp` | 5 | 旧/新配置格式、单位、阈值与容错 |
| `tests/test_report_logger.cpp` | 5 | 统计报告、完整报告与日志时间戳 |
| `tests/test_compressor.cpp` | 4 | 压缩机三态、状态命名、事件写入监控日志 |
| **合计** | **45** | |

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

## Git 工作流

仓库在 `main` 之外按功能模块拆分为以下独立分支，每个分支包含对应模块的源文件与 `README.md`：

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

完整的分支创建、Pull Request、代码评审和冲突解决流程见 [`GIT_WORKFLOW.md`](GIT_WORKFLOW.md)。

---

## 已知限制与后续改进

- 压缩机状态（运行/停止/报警）已由 `Compressor` 建模并纳入事件日志与报告；过滤器堵塞、安全阀动作仍作为后续可扩展的独立事件来源，当前由参数阈值状态与事件日志体现。
- 优化后已解决：重复加载配置不再重复添加传感器（`Monitor::addSensor` 按名称去重，`Operator` 重新加载时替换旧传感器）；未使用的 `Monitor::m_history`、`Operator::m_sensorList`、`monitorPtr` 已删除；空闲的 `ConsoleNotifier.cpp` 已移除（观察者为纯头文件实现）。
- 接口文件已更名为 `Observer.h`，`Obsever.h` 仅作为兼容转发保留。

---

## 作者

- 学生：Цяо Куань（乔宽），П-367 班 Ли Юэин（李玥盈）
- 学校：南乌拉尔国立大学（ЮУрГУ）
- 课程：编程技术（Технологии программирования）
- 年份：2026