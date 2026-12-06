#pragma once

#include "StatisticsSeries.h"

#include <vector>
#include <cstddef>

class StatisticsData
{
public:
    StatisticsData() = default;

    StatisticsData(
        std::vector<int> years,
        std::vector<StatisticsSeries> series
    );

    const std::vector<int> &years() const;
    const std::vector<StatisticsSeries> &series() const;

    bool empty() const;
    std::size_t yearCount() const;

private:
    std::vector<int> years_;
    std::vector<StatisticsSeries> series_;
};
