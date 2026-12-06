cmake_minimum_required(VERSION 3.20)

project(StatAnalyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

add_executable(StatAnalyzer
    src/main.cpp

    src/domain/StatisticsSeries.h
    src/domain/StatisticsSeries.cpp
    src/domain/StatisticsData.h
    src/domain/StatisticsData.cpp

    src/infrastructure/CsvReader.h
    src/infrastructure/CsvReader.cpp

    src/ui/MainWindow.h
    src/ui/MainWindow.cpp

    src/ui/AnalysisPage.h
    src/ui/AnalysisPage.cpp
)

target_link_libraries(StatAnalyzer PRIVATE
    Qt6::Widgets
    Qt6::Charts
)
