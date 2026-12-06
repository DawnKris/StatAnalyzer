#include "StatisticsData.h"

#include <utility>
#include <stdexcept>
#include <unordered_set>

StatisticsData::StatisticsData(
    std::vector<int> years,
    std::vector<StatisticsSeries> series
)
    : years_(std::move(years)),
      series_(std::move(series))
{
    if (years_.empty() || series_.empty())
    {
        throw std::invalid_argument(
            "Statistics data must not be empty"
        );
    }

    for (std::size_t i = 1; i < years_.size(); ++i)
    {
        if (years_[i] != years_[i - 1] + 1)
        {
            throw std::invalid_argument(
                "Years must be consecutive"
            );
        }
    }

    std::unordered_set<std::string> names;

    for (const auto &item : series_)
    {
        if (item.values().size() != years_.size())
        {
            throw std::invalid_argument(
                "Series size does not match year count"
            );
        }

        if (!names.insert(item.name()).second)
        {
            throw std::invalid_argument(
                "Duplicate series name"
            );
        }
    }
}

const std::vector<int> &StatisticsData::years() const
{
    return years_;
}

const std::vector<StatisticsSeries> &StatisticsData::series() const
{
    return series_;
}

bool StatisticsData::empty() const
{
    return years_.empty() || series_.empty();
}

std::size_t StatisticsData::yearCount() const
{
    return years_.size();
}
