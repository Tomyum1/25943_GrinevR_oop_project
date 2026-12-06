#include "statistics_dialog.h"
#include "rental_statistics.h"

#include <QBarCategoryAxis>
#include <QBarSeries>
#include <QBarSet>
#include <QChart>
#include <QChartView>
#include <QDate>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QSpinBox>
#include <QStringList>
#include <QValueAxis>
#include <QVBoxLayout>

#include <algorithm>

StatisticsDialog::StatisticsDialog(const RentalService& service, QWidget* parent)
    : QDialog(parent), service_(service), yearBox_(new QSpinBox(this)), totalLabel_(new QLabel(this)),
      incomeView_(new QChartView(this)), utilizationView_(new QChartView(this)) {
    setWindowTitle("Statistics");
    resize(900, 520);

    yearBox_->setRange(2000, 2100);
    yearBox_->setValue(QDate::currentDate().year());
    incomeView_->setRenderHint(QPainter::Antialiasing);
    utilizationView_->setRenderHint(QPainter::Antialiasing);

    auto* top = new QHBoxLayout;
    top->addWidget(new QLabel("Year:", this));
    top->addWidget(yearBox_);
    top->addStretch();
    top->addWidget(totalLabel_);

    auto* charts = new QHBoxLayout;
    charts->addWidget(incomeView_, 3);
    charts->addWidget(utilizationView_, 2);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(top);
    layout->addLayout(charts);

    connect(yearBox_, &QSpinBox::valueChanged, this, &StatisticsDialog::refresh);
    refresh();
}

void StatisticsDialog::refresh() {
    const RentalStatistics statistics(service_);
    const int year = yearBox_->value();

    auto* incomeSet = new QBarSet("Income");
    double maxIncome = 0.0;
    for (double value : statistics.incomeByMonth(year)) {
        *incomeSet << value;
        maxIncome = std::max(maxIncome, value);
    }
    auto* incomeSeries = new QBarSeries;
    incomeSeries->append(incomeSet);

    auto* incomeChart = new QChart;
    incomeChart->addSeries(incomeSeries);
    incomeChart->setTitle(QString("Income by month, %1").arg(year));
    incomeChart->legend()->hide();
    auto* months = new QBarCategoryAxis;
    months->append({"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"});
    incomeChart->addAxis(months, Qt::AlignBottom);
    incomeSeries->attachAxis(months);
    auto* incomeAxis = new QValueAxis;
    incomeAxis->setRange(0.0, maxIncome > 0.0 ? maxIncome * 1.1 : 1000.0);
    incomeAxis->setLabelFormat("%.0f");
    incomeAxis->applyNiceNumbers();
    incomeChart->addAxis(incomeAxis, Qt::AlignLeft);
    incomeSeries->attachAxis(incomeAxis);
    QChart* oldIncomeChart = incomeView_->chart();
    incomeView_->setChart(incomeChart);
    delete oldIncomeChart;

    const Date from(1, 1, year);
    const Date to(1, 1, year + 1);
    auto* usageSet = new QBarSet("Utilization");
    QStringList types;
    for (const auto& item : statistics.utilizationByType(from, to)) {
        types << QString::fromStdString(item.first);
        *usageSet << item.second;
    }
    auto* usageSeries = new QBarSeries;
    usageSeries->append(usageSet);

    auto* usageChart = new QChart;
    usageChart->addSeries(usageSeries);
    usageChart->setTitle(QString("Utilization by type, %1, %").arg(year));
    usageChart->legend()->hide();
    auto* typeAxis = new QBarCategoryAxis;
    typeAxis->append(types);
    usageChart->addAxis(typeAxis, Qt::AlignBottom);
    usageSeries->attachAxis(typeAxis);
    auto* percentAxis = new QValueAxis;
    percentAxis->setRange(0.0, 100.0);
    percentAxis->setLabelFormat("%.0f");
    usageChart->addAxis(percentAxis, Qt::AlignLeft);
    usageSeries->attachAxis(percentAxis);
    QChart* oldUsageChart = utilizationView_->chart();
    utilizationView_->setChart(usageChart);
    delete oldUsageChart;

    totalLabel_->setText(QString("Total for %1: %2").arg(year).arg(statistics.incomeForYear(year), 0, 'f', 2));
}
