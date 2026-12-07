#pragma once

#include <QWidget>
#include <QString>

#include "../domain/StatisticsData.h"

class QLabel;
class QPushButton;
class QTableWidget;
class QSpinBox;
class QChartView;

class AnalysisPage : public QWidget
{
public:
    explicit AnalysisPage(
        const QString &title,
        QWidget *parent = nullptr
    );

protected:
    virtual QString analyzeData() const;

    StatisticsData data_;

    QLabel *fileLabel_;
    QPushButton *openButton_;
    QTableWidget *table_;
    QChartView *chartView_;
    QSpinBox *windowSizeSpinBox_;
    QSpinBox *forecastYearsSpinBox_;
    QPushButton *forecastButton_;
    QLabel *resultLabel_;

private:
    void openFile();
    void updateTable();
    void updateChart(bool showForecast);
    void calculateForecast();
};
