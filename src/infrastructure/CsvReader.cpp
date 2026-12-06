#include "CsvReader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <utility>

namespace
{
    std::string trim(const std::string &value)
    {
        const auto first = value.find_first_not_of(
            " \t\r\n"
        );

        if (first == std::string::npos)
        {
            return "";
        }

        const auto last = value.find_last_not_of(
            " \t\r\n"
        );

        return value.substr(first, last - first + 1);
    }

    std::vector<std::string> split(
        const std::string &line
    )
    {
        std::vector<std::string> result;
        std::stringstream stream(line);
        std::string cell;

        while (std::getline(stream, cell, ';'))
        {
            result.push_back(trim(cell));
        }

        if (!line.empty() && line.back() == ';')
        {
            result.emplace_back("");
        }

        return result;
    }

    int parseYear(const std::string &value)
    {
        std::size_t position = 0;
        int year = std::stoi(value, &position);

        if (position != value.size() ||
            year < 1 || year > 9999)
        {
            throw std::runtime_error(
                "Invalid year: " + value
            );
        }

        return year;
    }

    double parseValue(const std::string &value)
    {
        std::size_t position = 0;
        double number = std::stod(value, &position);

        if (position != value.size())
        {
            throw std::runtime_error(
                "Invalid number: " + value
            );
        }

        return number;
    }
}

StatisticsData CsvReader::read(
    const std::string &filePath
) const
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Unable to open CSV file"
        );
    }

    std::string line;

    if (!std::getline(file, line))
    {
        throw std::runtime_error(
            "CSV file is empty"
        );
    }

    // Удаление UTF-8 BOM при его наличии
    if (line.starts_with("\xEF\xBB\xBF"))
    {
        line.erase(0, 3);
    }

    const auto headers = split(line);

    if (headers.size() < 2)
    {
        throw std::runtime_error(
            "CSV file must contain at least two columns"
        );
    }

    if (headers[0] != "Год" && headers[0] != "Year")
    {
        throw std::runtime_error(
            "First column must contain years"
        );
    }

    std::vector<int> years;

    std::vector<std::vector<double>> columns(
        headers.size() - 1
    );

    int lineNumber = 1;

    while (std::getline(file, line))
    {
        ++lineNumber;

        if (trim(line).empty())
        {
            continue;
        }

        const auto cells = split(line);

        if (cells.size() != headers.size())
        {
            throw std::runtime_error(
                "Invalid column count at line " +
                std::to_string(lineNumber)
            );
        }

        try
        {
            years.push_back(parseYear(cells[0]));

            for (std::size_t i = 1; i < cells.size(); ++i)
            {
                columns[i - 1].push_back(
                    parseValue(cells[i])
                );
            }
        }
        catch (const std::exception &error)
        {
            throw std::runtime_error(
                "Invalid data at line " +
                std::to_string(lineNumber) +
                ": " + error.what()
            );
        }
    }

    std::vector<StatisticsSeries> series;

    for (std::size_t i = 1; i < headers.size(); ++i)
    {
        series.emplace_back(
            headers[i],
            std::move(columns[i - 1])
        );
    }

    return StatisticsData(
        std::move(years),
        std::move(series)
    );
}
