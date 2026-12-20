cmake_minimum_required(VERSION 3.16)
project(compressor_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MSVC 强制 UTF‑8，只对微软编译器生效
if (MSVC)
    add_compile_options(/utf-8)
endif()

add_executable(compressor_app
    cpp/main.cpp
    cpp/ConfigLoader.cpp
    cpp/ConsoleNotifier.cpp
    cpp/DataProvider.cpp
    cpp/Logger.cpp
    cpp/Monitor.cpp
    cpp/Operator.cpp
    cpp/PressureSensor.cpp
    cpp/ReportGenerator.cpp
    cpp/Sensor.cpp
    cpp/StatCalculator.cpp
    cpp/TempSensor.cpp
    cpp/VibrationSensor.cpp
)

# 头文件目录
target_include_directories(compressor_app PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

# 复制 sensor_config.txt 到二进制输出目录
configure_file(
    "${PROJECT_SOURCE_DIR}/sensor_config.txt"
    "${CMAKE_BINARY_DIR}/sensor_config.txt"
    COPYONLY
)