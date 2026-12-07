#pragma once

#include "../domain/StatisticsData.h"

#include <string>

class CsvReader
{
public:
    StatisticsData read(
        const std::string &filePath
    ) const;
};
