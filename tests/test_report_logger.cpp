#include <gtest/gtest.h>
#include "ReportGenerator.h"
#include "Logger.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace
{
std::string readWholeFile(const fs::path& p)
{
    std::ifstream in(p);
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}
} // namespace

TEST(ReportGeneratorTest, EmptyHistoryProducesReportWithZeros)
{
    fs::path out = fs::temp_directory_path() / "compressor_test_report_empty.txt";
    fs::remove(out);

    ReportGenerator gen;
    ASSERT_TRUE(gen.makeReport({}, out.string()));

    std::string text = readWholeFile(out);
    EXPECT_NE(text.find("ОТЧЁТ"), std::string::npos);
    EXPECT_NE(text.find("Минимум: 0.00"), std::string::npos);
    EXPECT_NE(text.find("Максимум: 0.00"), std::string::npos);
    EXPECT_NE(text.find("Среднее значение: 0.00"), std::string::npos);
    EXPECT_NE(text.find("Количество измерений: 0"), std::string::npos);

    fs::remove(out);
}

TEST(ReportGeneratorTest, ReportContainsStatistics)
{
    fs::path out = fs::temp_directory_path() / "compressor_test_report.txt";
    fs::remove(out);

    ReportGenerator gen;
    ASSERT_TRUE(gen.makeReport({10.0, 20.0, 30.0, 40.0}, out.string()));

    std::string text = readWholeFile(out);
    EXPECT_NE(text.find("Минимум: 10.00"), std::string::npos);
    EXPECT_NE(text.find("Максимум: 40.00"), std::string::npos);
    EXPECT_NE(text.find("Среднее значение: 25.00"), std::string::npos);
    EXPECT_NE(text.find("Количество измерений: 4"), std::string::npos);

    fs::remove(out);
}

TEST(ReportGeneratorTest, InvalidOutputPathReturnsFalse)
{
    ReportGenerator gen;
    // Путь к существующему каталогу нельзя открыть как файл
    EXPECT_FALSE(gen.makeReport({1.0}, fs::temp_directory_path().string()));
}

TEST(ReportGeneratorTest, FullReportContainsDerivedIndicatorsAndEvents)
{
    fs::path out = fs::temp_directory_path() / "compressor_test_full_report.txt";
    fs::remove(out);

    std::vector<MeasurementRecord> records = {
        {"Расход", "м³/мин", 10.0, 100},
        {"Расход", "м³/мин", 20.0, 101},
        {"Давление", "МПа", 0.7, 100},
        {"Давление", "МПа", 0.7, 101},
    };
    std::vector<std::string> events = {
        "Датчик: Вибрация | Состояние: ПРЕДУПРЕЖДЕНИЕ",
        "Датчик: Температура | Состояние: АВАРИЯ",
    };

    ReportGenerator gen;
    ASSERT_TRUE(gen.makeReport(records, events, out.string(), 1.0, 60.0));

    std::string text = readWholeFile(out);
    EXPECT_NE(text.find("ОТЧЁТ ПО КОМПРЕССОРНОЙ СТАНЦИИ"), std::string::npos);
    EXPECT_NE(text.find("Средняя производительность: 15.00 м³/мин"), std::string::npos);
    EXPECT_NE(text.find("Выработка сжатого воздуха"), std::string::npos);
    EXPECT_NE(text.find("Наработка: 0.03 ч"), std::string::npos);
    EXPECT_NE(text.find("Энергоёмкость"), std::string::npos);
    EXPECT_NE(text.find("СОБЫТИЯ ПО КОМПРЕССОРУ"), std::string::npos);
    EXPECT_NE(text.find("ПРЕДУПРЕЖДЕНИЕ"), std::string::npos);
    EXPECT_NE(text.find("АВАРИЯ"), std::string::npos);

    fs::remove(out);
}

TEST(LoggerTest, WritesTimestampedMessagesToFile)
{
    fs::path f = fs::temp_directory_path() / "compressor_test_events.log";
    fs::remove(f);

    {
        Logger logger(f.string());
        logger.update("Датчик: Тест | Значение: 1 | Состояние: НОРМА");
        logger.update("второе событие");
    }

    std::string text = readWholeFile(f);
    EXPECT_EQ(text.find('['), 0u); // строка начинается с отметки времени
    EXPECT_NE(text.find("] Датчик: Тест | Значение: 1 | Состояние: НОРМА"), std::string::npos);
    EXPECT_NE(text.find("] второе событие"), std::string::npos);

    fs::remove(f);
}