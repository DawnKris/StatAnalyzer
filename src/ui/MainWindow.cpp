#include "MainWindow.h"
#include "AnalysisPage.h"
#include "CrimeAnalysisPage.h"
#include "DiseaseAnalysisPage.h"

#include <QWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QFont>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("StatAnalyzer — статистика и прогнозирование");
    resize(1200, 800);
    setMinimumSize(900, 600);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    // Общий заголовок приложения
    auto *header = new QLabel(
        "StatAnalyzer — статистический анализ и прогнозирование",
        central
    );

    QFont headerFont = header->font();
    headerFont.setPointSize(20);
    headerFont.setBold(true);

    header->setFont(headerFont);
    header->setAlignment(Qt::AlignCenter);

    layout->addWidget(header);

    // Вкладки индивидуальных заданий
    auto *tabs = new QTabWidget(central);

    tabs->addTab(
        new CrimeAnalysisPage(),
        "Преступность"
    );

    tabs->addTab(
        new DiseaseAnalysisPage(),
        "Инфекционные заболевания"
    );

    layout->addWidget(tabs, 1);

    setCentralWidget(central);

    statusBar()->showMessage("Для начала анализа выберите CSV-файл");
}
