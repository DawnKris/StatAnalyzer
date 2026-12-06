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
    src/application/MovingAverage.h
    src/application/MovingAverage.cpp
    src/application/DeclineAnalyzer.h
    src/application/DeclineAnalyzer.cpp

    src/ui/MainWindow.h
    src/ui/MainWindow.cpp

    src/ui/AnalysisPage.h
    src/ui/AnalysisPage.cpp

    src/ui/CrimeAnalysisPage.h
    src/ui/CrimeAnalysisPage.cpp
    src/ui/DiseaseAnalysisPage.h
    src/ui/DiseaseAnalysisPage.cpp
)

target_link_libraries(StatAnalyzer PRIVATE
    Qt6::Widgets
    Qt6::Charts
)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest REQUIRED)

    add_executable(StatAnalyzerTests
        tests/MovingAverageTest.cpp
        tests/DeclineAnalyzerTest.cpp

        src/application/MovingAverage.h
        src/application/MovingAverage.cpp

        src/application/DeclineAnalyzer.h
        src/application/DeclineAnalyzer.cpp

        src/domain/StatisticsSeries.h
        src/domain/StatisticsSeries.cpp
        src/domain/StatisticsData.h
        src/domain/StatisticsData.cpp
    )

    target_link_libraries(StatAnalyzerTests PRIVATE
        GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(StatAnalyzerTests)
endif()
