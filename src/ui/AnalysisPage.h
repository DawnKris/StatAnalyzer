#pragma once

#include <QWidget>
#include <QString>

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
    QLabel *fileLabel_;
    QPushButton *openButton_;
    QTableWidget *table_;
    QChartView *chartView_;
    QSpinBox *windowSizeSpinBox_;
    QSpinBox *forecastYearsSpinBox_;
    QPushButton *forecastButton_;
    QLabel *resultLabel_;
};
