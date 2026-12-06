#pragma once

#include <vector>

class MovingAverage
{
public:
    std::vector<double> forecast(
        const std::vector<double> &values,
        int windowSize,
        int forecastPeriods
    ) const;
};
