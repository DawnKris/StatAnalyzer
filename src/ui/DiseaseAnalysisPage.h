#pragma once

#include "AnalysisPage.h"

class DiseaseAnalysisPage : public AnalysisPage
{
public:
    explicit DiseaseAnalysisPage(
        QWidget *parent = nullptr
    );

protected:
    QString analyzeData() const override;
};
