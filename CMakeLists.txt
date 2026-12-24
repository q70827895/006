cmake_minimum_required(VERSION 3.24)
project(compressor_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MSVC 强制 UTF‑8 并启用标准异常语义（/EHsc 消除 C4530 警告），只对微软编译器生效
if (MSVC)
    add_compile_options(/utf-8 /EHsc)
endif()

# Ядро приложения (всё, кроме main.cpp): используется и приложением, и тестами
add_library(compressor_core STATIC
    cpp/Compressor.cpp
    cpp/ConfigLoader.cpp
    cpp/DataSourceStrategy.cpp
    cpp/DataProvider.cpp
    cpp/DewPointSensor.cpp
    cpp/FlowSensor.cpp
    cpp/Logger.cpp
    cpp/Monitor.cpp
    cpp/Operator.cpp
    cpp/PressureSensor.cpp
    cpp/ReportGenerator.cpp
    cpp/Sensor.cpp
    cpp/SensorFactory.cpp
    cpp/SensorState.cpp
    cpp/StatCalculator.cpp
    cpp/TempSensor.cpp
    cpp/VibrationSensor.cpp
)

target_include_directories(compressor_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# Повышенный уровень предупреждений и строгий режим соответствия стандарту
# применяются ко всем нашим целям (через PUBLIC), но не к внешним зависимостям
# вроде GoogleTest, чтобы не получать чужие предупреждения.
if (MSVC)
    target_compile_options(compressor_core PUBLIC /W4 /permissive-)
endif()

add_executable(compressor_app
    cpp/main.cpp
)

target_link_libraries(compressor_app PRIVATE compressor_core)

# 复制 sensor_config.txt 到二进制输出目录
configure_file(
    "${PROJECT_SOURCE_DIR}/sensor_config.txt"
    "${CMAKE_BINARY_DIR}/sensor_config.txt"
    COPYONLY
)

# 复制示例日志文件 journal.txt 到二进制输出目录
configure_file(
    "${PROJECT_SOURCE_DIR}/journal.txt"
    "${CMAKE_BINARY_DIR}/journal.txt"
    COPYONLY
)

# Модульные тесты (GoogleTest)
include(CTest)
if (BUILD_TESTING)
    add_subdirectory(tests)
endif()

# Документация Doxygen (цель "docs")
find_package(Doxygen QUIET)
if (NOT DOXYGEN_FOUND)
    # Запасной поиск: Doxygen установлен в E:/Doxygen и не добавлен в PATH
    find_program(DOXYGEN_EXECUTABLE NAMES doxygen
        HINTS "E:/Doxygen" "$ENV{DOXYGEN_HOME}")
endif()

if (DOXYGEN_FOUND OR DOXYGEN_EXECUTABLE)
    add_custom_target(docs
        COMMAND "${DOXYGEN_EXECUTABLE}" "${PROJECT_SOURCE_DIR}/Doxyfile"
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        COMMENT "Генерация документации Doxygen в каталог docs/html"
        VERBATIM
    )
else()
    message(STATUS "Doxygen не найден — цель docs недоступна (установите doxygen)")
endif()