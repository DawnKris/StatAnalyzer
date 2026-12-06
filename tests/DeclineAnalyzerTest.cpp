#include <gtest/gtest.h>

#include "../src/application/DeclineAnalyzer.h"

TEST(DeclineAnalyzerTest, CalculatesPercentage)
{
    StatisticsData data(
        {2024, 2025},
        {
            StatisticsSeries("A", {100.0, 75.0})
        }
    );

    DeclineAnalyzer analyzer;

    const auto result = analyzer.analyze(data);

    ASSERT_EQ(result.size(), 1u);
    EXPECT_DOUBLE_EQ(result[0].percentage, 25.0);
}

TEST(DeclineAnalyzerTest, SortsByDecline)
{
    StatisticsData data(
        {2024, 2025},
        {
            StatisticsSeries("A", {100.0, 80.0}),
            StatisticsSeries("B", {100.0, 40.0}),
            StatisticsSeries("C", {100.0, 60.0})
        }
    );

    DeclineAnalyzer analyzer;

    const auto result = analyzer.analyze(data);

    ASSERT_EQ(result.size(), 3u);

    EXPECT_EQ(result.front().name, "B");
    EXPECT_EQ(result.back().name, "A");

    EXPECT_DOUBLE_EQ(result.front().percentage, 60.0);
    EXPECT_DOUBLE_EQ(result.back().percentage, 20.0);
}

TEST(DeclineAnalyzerTest, IgnoresGrowingSeries)
{
    StatisticsData data(
        {2024, 2025},
        {
            StatisticsSeries("A", {100.0, 120.0}),
            StatisticsSeries("B", {100.0, 80.0})
        }
    );

    DeclineAnalyzer analyzer;

    const auto result = analyzer.analyze(data);

    ASSERT_EQ(result.size(), 1u);
    EXPECT_EQ(result[0].name, "B");
}

TEST(DeclineAnalyzerTest, IgnoresConstantSeries)
{
    StatisticsData data(
        {2024, 2025},
        {
            StatisticsSeries("A", {100.0, 100.0})
        }
    );

    DeclineAnalyzer analyzer;

    EXPECT_TRUE(analyzer.analyze(data).empty());
}

TEST(DeclineAnalyzerTest, HandlesZeroInitialValue)
{
    StatisticsData data(
        {2024, 2025},
        {
            StatisticsSeries("A", {0.0, 10.0})
        }
    );

    DeclineAnalyzer analyzer;

    EXPECT_TRUE(analyzer.analyze(data).empty());
}

TEST(DeclineAnalyzerTest, HandlesCompleteDecline)
{
    StatisticsData data(
        {2024, 2025},
        {
            StatisticsSeries("A", {100.0, 0.0})
        }
    );

    DeclineAnalyzer analyzer;

    const auto result = analyzer.analyze(data);

    ASSERT_EQ(result.size(), 1u);
    EXPECT_DOUBLE_EQ(result[0].percentage, 100.0);
}
