#pragma once

/// @file statistics_dialog.h
/// @brief Window with charts.

#include "rental_service.h"
#include "rental_statistics.h"

#include <QDialog>

class QChart;
class QChartView;
class QLabel;
class QSpinBox;

/// @brief Window with income and usage charts.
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
    /// @brief Creates the window and draws the charts for the current year.
    /// @param service Service with the data.
    /// @param parent Parent widget.
    explicit StatisticsDialog(const RentalService& service, QWidget* parent = nullptr);
};
