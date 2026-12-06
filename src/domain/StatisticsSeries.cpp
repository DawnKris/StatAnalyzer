#include "StatisticsSeries.h"

#include <utility>
#include <stdexcept>
#include <cmath>

StatisticsSeries::StatisticsSeries(
    std::string name,
    std::vector<double> values
)
    : name_(std::move(name)),
      values_(std::move(values))
{
    if (name_.empty())
    {
        throw std::invalid_argument(
            "Series name must not be empty"
        );
    }

    if (values_.empty())
    {
        throw std::invalid_argument(
            "Series must contain values"
        );
    }

    for (double value : values_)
    {
        if (!std::isfinite(value) || value < 0)
        {
            throw std::invalid_argument(
                "Invalid statistical value"
            );
        }
    }
}

const std::string &StatisticsSeries::name() const
{
    return name_;
}

const std::vector<double> &StatisticsSeries::values() const
{
    return values_;
}
