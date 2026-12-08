#include "statistics_dialog.h"
#include "rental_statistics.h"
#include "gui_helpers.h"

#include <QBarCategoryAxis>
#include <QBarSeries>
#include <QBarSet>
#include <QChart>
#include <QChartView>
#include <QDate>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QPieSeries>
#include <QPieSlice>
#include <QLabel>
#include <QPainter>
#include <QSpinBox>
#include <QStringList>
#include <QValueAxis>
#include <QVBoxLayout>

#include <algorithm>

StatisticsDialog::StatisticsDialog(const RentalService& service, QWidget* parent)
    : QDialog(parent), service_(service), yearBox_(new QSpinBox(this)), totalLabel_(new QLabel(this)),
      incomeView_(new QChartView(this)), utilizationView_(new QChartView(this)),
      levelView_(new QChartView(this)) {
    setWindowTitle("Статистика проката");
    resize(1000, 760);

    yearBox_->setRange(2000, 2100);
    yearBox_->setValue(QDate::currentDate().year());
    incomeView_->setRenderHint(QPainter::Antialiasing);
    utilizationView_->setRenderHint(QPainter::Antialiasing);
    levelView_->setRenderHint(QPainter::Antialiasing);
    totalLabel_->setObjectName("priceLabel");

    auto* top = new QHBoxLayout;
    top->addWidget(new QLabel("Год:", this));
    top->addWidget(yearBox_);
    top->addStretch();
    top->addWidget(totalLabel_);

    auto* charts = new QGridLayout;
    charts->addWidget(incomeView_, 0, 0, 1, 2);
    charts->addWidget(utilizationView_, 1, 0);
    charts->addWidget(levelView_, 1, 1);
    charts->setColumnStretch(0, 3);
    charts->setColumnStretch(1, 2);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(top);
    layout->addLayout(charts);

    connect(yearBox_, &QSpinBox::valueChanged, this, &StatisticsDialog::refresh);
    refresh();
}

void StatisticsDialog::refresh() {
    const RentalStatistics statistics(service_);
    const int year = yearBox_->value();

    auto* incomeSet = new QBarSet("Выручка");
    double maxIncome = 0.0;
    for (double value : statistics.incomeByMonth(year)) {
        *incomeSet << value;
        maxIncome = std::max(maxIncome, value);
    }
    auto* incomeSeries = new QBarSeries;
    incomeSeries->append(incomeSet);

    auto* incomeChart = new QChart;
    incomeChart->addSeries(incomeSeries);
    incomeChart->setTitle(QString("Выручка по месяцам, %1").arg(year));
    incomeChart->legend()->hide();
    auto* months = new QBarCategoryAxis;
    months->append({"янв", "фев", "мар", "апр", "май", "июн", "июл", "авг", "сен", "окт", "ноя", "дек"});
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
    auto* usageSet = new QBarSet("Загрузка");
    QStringList types;
    for (const auto& item : statistics.utilizationByType(from, to)) {
        types << typeTitle(item.first);
        *usageSet << item.second;
    }
    auto* usageSeries = new QBarSeries;
    usageSeries->append(usageSet);

    auto* usageChart = new QChart;
    usageChart->addSeries(usageSeries);
    usageChart->setTitle(QString("Загрузка по типам, %"));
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

    auto* levelSeries = new QPieSeries;
    for (const auto& item : statistics.incomeByClientLevel()) {
        if (item.second > 0.0) {
            levelSeries->append(levelTitle(item.first), item.second);
        }
    }
    for (QPieSlice* slice : levelSeries->slices()) {
        slice->setLabel(QString("%1: %2%").arg(slice->label()).arg(slice->percentage() * 100.0, 0, 'f', 0));
    }
    levelSeries->setHoleSize(0.35);
    auto* levelChart = new QChart;
    levelChart->addSeries(levelSeries);
    levelChart->setTitle("Выручка по уровням клиентов");
    levelChart->legend()->setAlignment(Qt::AlignBottom);
    QChart* oldLevelChart = levelView_->chart();
    levelView_->setChart(levelChart);
    delete oldLevelChart;

    totalLabel_->setText(QString("Выручка за %1 год: %2").arg(year).arg(money(statistics.incomeForYear(year))));
}
