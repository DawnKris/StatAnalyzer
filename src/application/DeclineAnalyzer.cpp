#include "DeclineAnalyzer.h"

#include <algorithm>

std::vector<DeclineResult> DeclineAnalyzer::analyze(
    const StatisticsData &data
) const
{
    std::vector<DeclineResult> results;

    for (const auto &series : data.series())
    {
        const auto &values = series.values();

        if (values.size() < 2)
        {
            continue;
        }

        const double initial = values.front();
        const double final = values.back();

        // Учитываем только показатели,
        // для которых наблюдается снижение.
        if (initial <= 0.0 || final >= initial)
        {
            continue;
        }

        const double percentage =
            (initial - final) / initial * 100.0;

        results.push_back({
            series.name(),
            initial,
            final,
            percentage
        });
    }

    // Сортировка по убыванию величины снижения.
    std::sort(
        results.begin(),
        results.end(),
        [](const DeclineResult &a,
           const DeclineResult &b)
        {
            return a.percentage > b.percentage;
        }
    );

    return results;
}

