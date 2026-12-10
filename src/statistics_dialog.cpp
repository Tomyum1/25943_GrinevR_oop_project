#include "statistics_dialog.h"
#include "gui_helpers.h"

#include <QBarCategoryAxis>
#include <QBarSeries>
#include <QBarSet>
#include <QChart>
#include <QChartView>
#include <QDate>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPieSeries>
#include <QPieSlice>
#include <QSpinBox>
#include <QStringList>
#include <QValueAxis>
#include <QVBoxLayout>

StatisticsDialog::StatisticsDialog(const RentalService& service, QWidget* parent)
    : QDialog(parent), service_(service) {
    setWindowTitle("Статистика проката");
    resize(1000, 760);

    yearBox_ = new QSpinBox(this);
    yearBox_->setRange(2000, 2100);
    yearBox_->setValue(QDate::currentDate().year());
    totalLabel_ = new QLabel(this);
    totalLabel_->setObjectName("priceLabel");

    incomeView_ = new QChartView(this);
    incomeView_->setRenderHint(QPainter::Antialiasing);
    utilizationView_ = new QChartView(this);
    utilizationView_->setRenderHint(QPainter::Antialiasing);
    levelView_ = new QChartView(this);
    levelView_->setRenderHint(QPainter::Antialiasing);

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

void StatisticsDialog::replaceChart(QChartView* view, QChart* chart) {
    QChart* oldChart = view->chart();
    view->setChart(chart);
    delete oldChart;
}

void StatisticsDialog::refresh() {
    const RentalStatistics statistics(service_);
    const int year = yearBox_->value();

    showIncome(statistics, year);
    showUtilization(statistics, year);
    showLevels(statistics);
    const QString total = money(statistics.incomeForYear(year));
    totalLabel_->setText(QString("Выручка за %1 год: %2").arg(year).arg(total));
}

void StatisticsDialog::showIncome(const RentalStatistics& statistics, int year) {
    auto* incomeSet = new QBarSet("Выручка");
    double maxIncome = 0.0;
    for (double value : statistics.incomeByMonth(year)) {
        *incomeSet << value;
        if (value > maxIncome) {
            maxIncome = value;
        }
    }

    auto* series = new QBarSeries;
    series->append(incomeSet);

    auto* months = new QBarCategoryAxis;
    months->append({"янв", "фев", "мар", "апр", "май", "июн", "июл", "авг", "сен", "окт", "ноя", "дек"});
    auto* incomeAxis = new QValueAxis;
    incomeAxis->setRange(0.0, maxIncome > 0.0 ? maxIncome * 1.1 : 1000.0);
    incomeAxis->setLabelFormat("%.0f");
    incomeAxis->applyNiceNumbers();

    auto* chart = new QChart;
    chart->setTitle(QString("Выручка по месяцам, %1").arg(year));
    chart->legend()->hide();
    chart->addSeries(series);
    chart->addAxis(months, Qt::AlignBottom);
    chart->addAxis(incomeAxis, Qt::AlignLeft);
    series->attachAxis(months);
    series->attachAxis(incomeAxis);
    replaceChart(incomeView_, chart);
}

void StatisticsDialog::showUtilization(const RentalStatistics& statistics, int year) {
    auto* usageSet = new QBarSet("Загрузка");
    QStringList types;
    for (const auto& item : statistics.utilizationByType(Date(1, 1, year), Date(1, 1, year + 1))) {
        types << typeTitle(item.first);
        *usageSet << item.second;
    }
    auto* series = new QBarSeries;
    series->append(usageSet);

    auto* typeAxis = new QBarCategoryAxis;
    typeAxis->append(types);
    auto* percentAxis = new QValueAxis;
    percentAxis->setRange(0.0, 100.0);
    percentAxis->setLabelFormat("%.0f");

    auto* chart = new QChart;
    chart->setTitle("Загрузка по типам, %");
    chart->legend()->hide();
    chart->addSeries(series);
    chart->addAxis(typeAxis, Qt::AlignBottom);
    chart->addAxis(percentAxis, Qt::AlignLeft);
    series->attachAxis(typeAxis);
    series->attachAxis(percentAxis);
    replaceChart(utilizationView_, chart);
}

void StatisticsDialog::showLevels(const RentalStatistics& statistics) {
    auto* series = new QPieSeries;
    for (const auto& item : statistics.incomeByClientLevel()) {
        if (item.second > 0.0) {
            series->append(levelTitle(item.first), item.second);
        }
    }
    for (QPieSlice* slice : series->slices()) {
        const QString percent = QString::number(slice->percentage() * 100.0, 'f', 0);
        slice->setLabel(slice->label() + ": " + percent + "%");
    }
    series->setHoleSize(0.35);

    auto* chart = new QChart;
    chart->setTitle("Выручка по уровням клиентов");
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->addSeries(series);
    replaceChart(levelView_, chart);
}
