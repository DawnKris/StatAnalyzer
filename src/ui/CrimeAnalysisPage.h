#pragma once

#include "AnalysisPage.h"

class CrimeAnalysisPage : public AnalysisPage
{
public:
    explicit CrimeAnalysisPage(
        QWidget *parent = nullptr
    );

protected:
    QString analyzeData() const override;
};
