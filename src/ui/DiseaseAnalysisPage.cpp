#include "DiseaseAnalysisPage.h"

#include "../application/DeclineAnalyzer.h"

DiseaseAnalysisPage::DiseaseAnalysisPage(
    QWidget *parent
)
    : AnalysisPage(
        "Анализ инфекционных заболеваний в России",
        parent
    )
{
}

QString DiseaseAnalysisPage::analyzeData() const
{
    if (data_.empty())
    {
        return "Нет данных для анализа.";
    }

    DeclineAnalyzer analyzer;

    const auto results = analyzer.analyze(data_);

    QString text = QString(
        "Период анализа: %1–%2 гг.\n"
    )
        .arg(data_.years().front())
        .arg(data_.years().back());

    if (results.empty())
    {
        return text +
            "Снижение заболеваемости по представленным "
            "показателям не обнаружено.";
    }

    const auto &maximum = results.front();
    const auto &minimum = results.back();

    text += QString(
        "Наибольшее снижение заболеваемости: "
        "%1 — %2% (с %3 до %4).\n"
    )
        .arg(QString::fromStdString(maximum.name))
        .arg(maximum.percentage, 0, 'f', 2)
        .arg(maximum.initialValue)
        .arg(maximum.finalValue);

    text += QString(
        "Наименьшее снижение заболеваемости: "
        "%1 — %2% (с %3 до %4)."
    )
        .arg(QString::fromStdString(minimum.name))
        .arg(minimum.percentage, 0, 'f', 2)
        .arg(minimum.initialValue)
        .arg(minimum.finalValue);

    return text;
}
