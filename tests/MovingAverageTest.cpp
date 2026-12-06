#include <gtest/gtest.h>
#include <stdexcept>

#include "../src/application/MovingAverage.h"

TEST(MovingAverageTest, CalculatesSinglePeriod)
{
    MovingAverage calculator;

    const auto result = calculator.forecast(
        {90.0, 120.0, 150.0},
        3,
        1
    );

    ASSERT_EQ(result.size(), 1u);
    EXPECT_DOUBLE_EQ(result[0], 120.0);
}

TEST(MovingAverageTest, CalculatesMultiplePeriods)
{
    MovingAverage calculator;

    const auto result = calculator.forecast(
        {90.0, 120.0, 150.0},
        3,
        3
    );

    ASSERT_EQ(result.size(), 3u);

    EXPECT_DOUBLE_EQ(result[0], 120.0);
    EXPECT_DOUBLE_EQ(result[1], 130.0);
    EXPECT_NEAR(result[2], 133.333333, 0.000001);
}

TEST(MovingAverageTest, UsesLastValuesOfSeries)
{
    MovingAverage calculator;

    const auto result = calculator.forecast(
        {10.0, 20.0, 30.0, 40.0, 50.0},
        2,
        1
    );

    ASSERT_EQ(result.size(), 1u);
    EXPECT_DOUBLE_EQ(result[0], 45.0);
}

TEST(MovingAverageTest, HandlesWindowSizeOne)
{
    MovingAverage calculator;

    const auto result = calculator.forecast(
        {10.0, 20.0, 30.0},
        1,
        3
    );

    ASSERT_EQ(result.size(), 3u);

    for (double value : result)
    {
        EXPECT_DOUBLE_EQ(value, 30.0);
    }
}

TEST(MovingAverageTest, HandlesConstantSeries)
{
    MovingAverage calculator;

    const auto result = calculator.forecast(
        {100.0, 100.0, 100.0, 100.0},
        3,
        5
    );

    ASSERT_EQ(result.size(), 5u);

    for (double value : result)
    {
        EXPECT_DOUBLE_EQ(value, 100.0);
    }
}

TEST(MovingAverageTest, DoesNotModifyOriginalData)
{
    MovingAverage calculator;

    const std::vector<double> values = {
        10.0, 20.0, 30.0
    };

    const auto original = values;

    calculator.forecast(values, 2, 5);

    EXPECT_EQ(values, original);
}

TEST(MovingAverageTest, RejectsEmptySeries)
{
    MovingAverage calculator;

    EXPECT_THROW(
        calculator.forecast({}, 3, 5),
        std::invalid_argument
    );
}

TEST(MovingAverageTest, RejectsZeroWindowSize)
{
    MovingAverage calculator;

    EXPECT_THROW(
        calculator.forecast({10.0, 20.0, 30.0}, 0, 5),
        std::invalid_argument
    );
}

TEST(MovingAverageTest, RejectsNegativeWindowSize)
{
    MovingAverage calculator;

    EXPECT_THROW(
        calculator.forecast({10.0, 20.0, 30.0}, -2, 5),
        std::invalid_argument
    );
}

TEST(MovingAverageTest, RejectsOversizedWindow)
{
    MovingAverage calculator;

    EXPECT_THROW(
        calculator.forecast({10.0, 20.0, 30.0}, 4, 5),
        std::invalid_argument
    );
}

TEST(MovingAverageTest, RejectsZeroForecastPeriods)
{
    MovingAverage calculator;

    EXPECT_THROW(
        calculator.forecast({10.0, 20.0, 30.0}, 2, 0),
        std::invalid_argument
    );
}

TEST(MovingAverageTest, RejectsNegativeForecastPeriods)
{
    MovingAverage calculator;

    EXPECT_THROW(
        calculator.forecast({10.0, 20.0, 30.0}, 2, -5),
        std::invalid_argument
    );
}
