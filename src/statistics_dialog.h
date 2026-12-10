#pragma once

#include "rental_service.h"
#include "rental_statistics.h"

#include <QDialog>

class QChart;
class QChartView;
class QLabel;
class QSpinBox;

class StatisticsDialog : public QDialog {
    Q_OBJECT

private:
    const RentalService& service_;

    QSpinBox* yearBox_ = nullptr;
    QLabel* totalLabel_ = nullptr;
    QChartView* incomeView_ = nullptr;
    QChartView* utilizationView_ = nullptr;
    QChartView* levelView_ = nullptr;

    static void replaceChart(QChartView* view, QChart* chart);
    void showIncome(const RentalStatistics& statistics, int year);
    void showUtilization(const RentalStatistics& statistics, int year);
    void showLevels(const RentalStatistics& statistics);

private slots:
    void refresh();

public:
    explicit StatisticsDialog(const RentalService& service, QWidget* parent = nullptr);
};
