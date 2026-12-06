#include "MovingAverage.h"

#include <numeric>

std::vector<double> MovingAverage::forecast(
    const std::vector<double> &values,
    int windowSize,
    int forecastPeriods
) const
{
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
