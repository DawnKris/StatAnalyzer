#pragma once

#include "../domain/StatisticsData.h"

#include <string>
#include <vector>

struct DeclineResult
{
    std::string name;
    double initialValue;
    double finalValue;
    double percentage;
};

class DeclineAnalyzer
{
public:
    std::vector<DeclineResult> analyze(
        const StatisticsData &data
    ) const;
};
