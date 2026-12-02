#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <Qt>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("StatAnalyzer");
    window.resize(1100, 750);

    auto *label = new QLabel(
        "Приложение статистического анализа данных",
        &window
    );

    label->setAlignment(Qt::AlignCenter);

    window.setCentralWidget(label);
    window.show();

    return app.exec();
}