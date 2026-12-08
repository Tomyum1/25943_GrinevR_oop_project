#pragma once

#include "rental_service.h"

#include <QDialog>

class QChartView;
class QLabel;
class QSpinBox;

class StatisticsDialog : public QDialog {
    Q_OBJECT

private:
    const RentalService& service_;

    QSpinBox* yearBox_;
    QLabel* totalLabel_;
    QChartView* incomeView_;
    QChartView* utilizationView_;
    QChartView* levelView_;

private slots:
    void refresh();

public:
    explicit StatisticsDialog(const RentalService& service, QWidget* parent = nullptr);
};
