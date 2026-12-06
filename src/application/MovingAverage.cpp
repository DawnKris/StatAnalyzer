#include "MovingAverage.h"

#include <numeric>
#include <stdexcept>
#include <cstddef>

std::vector<double> MovingAverage::forecast(
    const std::vector<double> &values,
    int windowSize,
    int forecastPeriods
) const
{
    if (values.empty())
    {
        throw std::invalid_argument(
            "Input series must not be empty"
        );
    }

    if (windowSize <= 0 ||
        static_cast<std::size_t>(windowSize) > values.size())
    {
        throw std::invalid_argument(
            "Invalid moving average window size"
        );
    }

    if (forecastPeriods <= 0)
    {
        throw std::invalid_argument(
            "Forecast period count must be positive"
        );
    }

    std::vector<double> history = values;
    std::vector<double> result;

    for (int i = 0; i < forecastPeriods; ++i)
    {
        double sum = std::accumulate(
            history.end() - windowSize,
            history.end(),
            0.0
        );

        double average = sum / windowSize;

        result.push_back(average);
        history.push_back(average);
    }

    return result;
}
