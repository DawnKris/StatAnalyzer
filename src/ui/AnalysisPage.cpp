#include "AnalysisPage.h"
#include "../infrastructure/CsvReader.h"
#include "../application/MovingAverage.h"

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
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QLineSeries>
#include <QValueAxis>
#include <QLegend>
#include <QPen>
#include <QColor>
#include <QStringList>

#include <algorithm>
#include <exception>
#include <utility>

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

    connect(
        openButton_,
        &QPushButton::clicked,
        this,
        &AnalysisPage::openFile
    );

    connect(
        forecastButton_,
        &QPushButton::clicked,
        this,
        &AnalysisPage::calculateForecast
    );
}

void AnalysisPage::openFile()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Открыть файл статистических данных",
        QString(),
        "CSV-файлы (*.csv);;Все файлы (*)"
    );

    if (filePath.isEmpty())
    {
        return;
    }

    try
    {
        CsvReader reader;

        auto loadedData = reader.read(
            filePath.toStdString()
        );

        if (loadedData.yearCount() != 15)
        {
            QMessageBox::warning(
                this,
                "Некорректные данные",
                "Файл должен содержать данные за 15 лет."
            );

            return;
        }

        data_ = std::move(loadedData);

        fileLabel_->setText(
            QFileInfo(filePath).fileName()
        );

        fileLabel_->setToolTip(filePath);

        windowSizeSpinBox_->setMaximum(
            static_cast<int>(data_.yearCount())
        );

        updateTable();
        updateChart(false);

        resultLabel_->setText(analyzeData());

        forecastButton_->setEnabled(true);
    }
    catch (const std::exception &error)
    {
        QMessageBox::critical(
            this,
            "Ошибка загрузки файла",
            QString("Не удалось загрузить данные:\n%1")
                .arg(QString::fromUtf8(error.what()))
        );
    }
}

void AnalysisPage::updateTable()
{
    table_->clear();

    const auto &years = data_.years();
    const auto &series = data_.series();

    table_->setRowCount(
        static_cast<int>(years.size())
    );

    table_->setColumnCount(
        static_cast<int>(series.size()) + 1
    );

    QStringList headers;
    headers << "Год";

    for (const auto &item : series)
    {
        headers << QString::fromStdString(
            item.name()
        );
    }

    table_->setHorizontalHeaderLabels(headers);

    for (std::size_t row = 0; row < years.size(); ++row)
    {
        auto *yearItem = new QTableWidgetItem(
            QString::number(years[row])
        );

        yearItem->setTextAlignment(Qt::AlignCenter);

        table_->setItem(
            static_cast<int>(row),
            0,
            yearItem
        );

        for (std::size_t col = 0; col < series.size(); ++col)
        {
            auto *valueItem = new QTableWidgetItem(
                QString::number(
                    series[col].values()[row],
                    'f',
                    2
                )
            );

            valueItem->setTextAlignment(
                Qt::AlignCenter
            );

            table_->setItem(
                static_cast<int>(row),
                static_cast<int>(col) + 1,
                valueItem
            );
        }
    }

    table_->horizontalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents
    );

    table_->horizontalHeader()->setStretchLastSection(
        true
    );

    table_->verticalHeader()->hide();
}

void AnalysisPage::updateChart(bool showForecast)
{
    if (data_.empty())
    {
        return;
    }

    const auto &years = data_.years();
    const auto &series = data_.series();

    const int windowSize = windowSizeSpinBox_->value();
    const int forecastYears = forecastYearsSpinBox_->value();

    MovingAverage calculator;

    auto *chart = chartView_->chart();

    chart->removeAllSeries();

    for (auto *axis : chart->axes())
    {
        chart->removeAxis(axis);
        delete axis;
    }

    chart->setTitle(
        showForecast
            ? "Исходные данные и прогноз"
            : "Динамика статистических показателей"
    );

    const std::vector<QColor> colors = {
        QColor("#2563eb"),
        QColor("#dc2626"),
        QColor("#16a34a"),
        QColor("#9333ea"),
        QColor("#ea580c"),
        QColor("#0891b2")
    };

    double maxValue = 0.0;

    auto *axisX = new QValueAxis();
    auto *axisY = new QValueAxis();

    axisX->setTitleText("Год");
    axisX->setLabelFormat("%d");

    axisY->setTitleText("Значение");
    axisY->setLabelFormat("%.1f");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    for (std::size_t i = 0; i < series.size(); ++i)
    {
        const auto &item = series[i];
        const auto &values = item.values();

        const QColor color = colors[i % colors.size()];

        const QString name = QString::fromStdString(
            item.name()
        );

        auto *actualSeries = new QLineSeries();

        actualSeries->setName(name);

        QPen actualPen(color);
        actualPen.setWidth(2);

        actualSeries->setPen(actualPen);
        actualSeries->setPointsVisible(true);

        for (std::size_t j = 0; j < years.size(); ++j)
        {
            actualSeries->append(
                years[j],
                values[j]
            );

            maxValue = std::max(
                maxValue,
                values[j]
            );
        }

        chart->addSeries(actualSeries);

        actualSeries->attachAxis(axisX);
        actualSeries->attachAxis(axisY);

        if (showForecast)
        {
            const auto forecast = calculator.forecast(
                values,
                windowSize,
                forecastYears
            );

            auto *forecastSeries = new QLineSeries();

            forecastSeries->setName(
                name + " (прогноз)"
            );

            QPen forecastPen(color);
            forecastPen.setWidth(2);
            forecastPen.setStyle(Qt::DashLine);

            forecastSeries->setPen(forecastPen);
            forecastSeries->setPointsVisible(true);

            // Соединение прогноза с последним
            // фактическим значением
            forecastSeries->append(
                years.back(),
                values.back()
            );

            for (std::size_t j = 0; j < forecast.size(); ++j)
            {
                forecastSeries->append(
                    years.back() + static_cast<int>(j) + 1,
                    forecast[j]
                );

                maxValue = std::max(
                    maxValue,
                    forecast[j]
                );
            }

            chart->addSeries(forecastSeries);

            forecastSeries->attachAxis(axisX);
            forecastSeries->attachAxis(axisY);
        }
    }

    const int lastYear = years.back() +
        (showForecast ? forecastYears : 0);

    axisX->setRange(
        years.front(),
        lastYear
    );

    axisX->setTickType(QValueAxis::TicksDynamic);
    axisX->setTickAnchor(years.front());

    axisX->setTickInterval(
        std::max(
            1,
            (lastYear - years.front() + 7) / 8
        )
    );

    axisY->setRange(
        0.0,
        std::max(1.0, maxValue * 1.1)
    );

    axisY->setTickCount(6);

    chart->legend()->show();
    chart->legend()->setAlignment(Qt::AlignBottom);
}

void AnalysisPage::calculateForecast()
{
    if (data_.empty())
    {
        return;
    }

    try
    {
        updateChart(true);
    }
    catch (const std::exception &error)
    {
        QMessageBox::critical(
            this,
            "Ошибка прогнозирования",
            QString::fromUtf8(error.what())
        );
    }
}

QString AnalysisPage::analyzeData() const
{
    if (data_.empty())
    {
        return "Нет данных для анализа.";
    }

    return QString(
        "Загружены данные за период %1–%2 гг.\n"
        "Количество статистических показателей: %3."
    )
        .arg(data_.years().front())
        .arg(data_.years().back())
        .arg(static_cast<int>(data_.series().size()));
}

