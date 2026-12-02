#include "AnalysisPage.h"

#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QSplitter>
#include <QChart>
#include <QChartView>
#include <QPainter>
#include <QFont>

AnalysisPage::AnalysisPage(
    const QString &title,
    QWidget *parent
)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);

    // Заголовок раздела
    auto *titleLabel = new QLabel(title, this);

    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    mainLayout->addWidget(titleLabel);

    // Панель загрузки файла
    auto *fileLayout = new QHBoxLayout();

    openButton_ = new QPushButton("Открыть файл", this);
    fileLabel_ = new QLabel("Файл не выбран", this);

    fileLayout->addWidget(openButton_);
    fileLayout->addWidget(fileLabel_, 1);

    mainLayout->addLayout(fileLayout);

    // Таблица исходных данных
    table_ = new QTableWidget(this);

    table_->setColumnCount(2);
    table_->setHorizontalHeaderLabels(
        {"Год", "Данные"}
    );

    table_->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    table_->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    table_->setAlternatingRowColors(true);

    // Область построения графика
    auto *chart = new QChart();
    chart->setTitle("Нет данных");
    chart->legend()->hide();

    chartView_ = new QChartView(chart, this);
    chartView_->setRenderHint(QPainter::Antialiasing);

    // Разделитель между таблицей и графиком
    auto *splitter = new QSplitter(Qt::Horizontal, this);

    splitter->addWidget(table_);
    splitter->addWidget(chartView_);

    // Запрещаем полное сворачивание областей
    splitter->setChildrenCollapsible(false);

    // Минимальные размеры компонентов
    table_->setMinimumWidth(250);
    chartView_->setMinimumWidth(350);

    // Коэффициенты растяжения
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);

    // Начальное распределение пространства
    splitter->setSizes({400, 600});

    mainLayout->addWidget(splitter, 1);

    // Настройки прогнозирования
    auto *forecastGroup = new QGroupBox(
        "Настройки прогнозирования",
        this
    );

    auto *forecastLayout = new QHBoxLayout(forecastGroup);

    windowSizeSpinBox_ = new QSpinBox(forecastGroup);
    windowSizeSpinBox_->setRange(1, 15);
    windowSizeSpinBox_->setValue(3);

    forecastYearsSpinBox_ = new QSpinBox(forecastGroup);
    forecastYearsSpinBox_->setRange(1, 20);
    forecastYearsSpinBox_->setValue(5);

    forecastButton_ = new QPushButton(
        "Рассчитать прогноз",
        forecastGroup
    );

    forecastButton_->setEnabled(false);

    forecastLayout->addWidget(
        new QLabel("Окно скользящей средней:")
    );

    forecastLayout->addWidget(windowSizeSpinBox_);

    forecastLayout->addWidget(
        new QLabel("Количество лет прогноза:")
    );

    forecastLayout->addWidget(forecastYearsSpinBox_);
    forecastLayout->addStretch();
    forecastLayout->addWidget(forecastButton_);

    mainLayout->addWidget(forecastGroup);

    // Результаты статистического анализа
    auto *resultGroup = new QGroupBox(
        "Результаты анализа",
        this
    );

    auto *resultLayout = new QVBoxLayout(resultGroup);

    resultLabel_ = new QLabel(
        "Загрузите файл для выполнения анализа.",
        resultGroup
    );

    resultLabel_->setWordWrap(true);

    resultLayout->addWidget(resultLabel_);
    mainLayout->addWidget(resultGroup);
}
