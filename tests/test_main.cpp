#include <gtest/gtest.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char** argv)
{
#ifdef _WIN32
    // Переключаем консоль (cmd) в UTF-8, чтобы русский текст не превращался в кракозябры
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}