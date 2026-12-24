include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(compressor_tests
    test_main.cpp
    test_sensor.cpp
    test_stat.cpp
    test_dataprovider.cpp
    test_monitor.cpp
    test_configloader.cpp
    test_report_logger.cpp
    test_compressor.cpp
)

# GTest::gtest (без gtest_main): собственная main() с переключением консоли в UTF-8
target_link_libraries(compressor_tests PRIVATE
    compressor_core
    GTest::gtest
)

include(GoogleTest)
gtest_discover_tests(compressor_tests)