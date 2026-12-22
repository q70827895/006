# 构建与文档模块（build-docs）

本分支是课程项目“压缩机站参数采集与监控系统”的独立模块分支，仅包含该模块的源文件。

## 模块职责

CMakeLists.txt 定义 compressor_core、compressor_app、compressor_tests 与 docs 目标；Doxyfile 配置 Doxygen 文档；.gitignore 忽略构建产物与生成文档。

## 包含文件

- `CMakeLists.txt`
- `Doxyfile`
- `.gitignore`

> 完整可构建工程位于 `main` 分支；本分支用于按功能模块分别提交与评审。
