#pragma once

#include <string>
#include <vector>

class StatisticsSeries
{
public:
    StatisticsSeries(
        std::string name,
        std::vector<double> values
    );

    const std::string &name() const;
    const std::vector<double> &values() const;

private:
    std::string name_;
    std::vector<double> values_;
};
