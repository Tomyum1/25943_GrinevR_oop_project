#include "main_window.h"
#include "price_calculator.h"
#include "bicycle.h"
#include "fine_policy.h"
#include "repository.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"
#include "statistics_dialog.h"

#include <QBrush>
#include <QColor>
#include <QDate>
#include <QFileDialog>
#include <QHeaderView>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>

#include <exception>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), service_(createService()), fileName_("rental_data.txt"),
      tabs_(new QTabWidget(this)), inventoryTable_(new QTableWidget(this)),
      clientsTable_(new QTableWidget(this)), contractsTable_(new QTableWidget(this)),
      bookingsTable_(new QTableWidget(this)),
      statusLabel_(new QLabel(this)) {
    setWindowTitle("Sport equipment rental");
    resize(900, 500);

    inventoryTable_->setColumnCount(6);
    inventoryTable_->setHorizontalHeaderLabels({"ID", "Name", "Type", "Size", "Price per day", "Status"});
    inventoryTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    inventoryTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    inventoryTable_->horizontalHeader()->setStretchLastSection(true);
    inventoryTable_->verticalHeader()->setVisible(false);

    clientsTable_->setColumnCount(5);
    clientsTable_->setHorizontalHeaderLabels({"ID", "Full name", "Phone", "Passport", "Level"});
    clientsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    clientsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    clientsTable_->horizontalHeader()->setStretchLastSection(true);
    clientsTable_->verticalHeader()->setVisible(false);

    contractsTable_->setColumnCount(9);
    contractsTable_->setHorizontalHeaderLabels({"No.", "Client", "Equipment", "Start", "End",
                                                "Price", "Returned", "Fine", "Status"});
    contractsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    contractsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    contractsTable_->horizontalHeader()->setStretchLastSection(true);
    contractsTable_->verticalHeader()->setVisible(false);

    bookingsTable_->setColumnCount(6);
    bookingsTable_->setHorizontalHeaderLabels({"No.", "Client", "Equipment", "From", "To", "Status"});
    bookingsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bookingsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    bookingsTable_->horizontalHeader()->setStretchLastSection(true);
    bookingsTable_->verticalHeader()->setVisible(false);

    tabs_->addTab(inventoryTable_, "Inventory");
    tabs_->addTab(clientsTable_, "Clients");
    tabs_->addTab(contractsTable_, "Contracts");
    tabs_->addTab(bookingsTable_, "Bookings");
    setCentralWidget(tabs_);
    statusBar()->addWidget(statusLabel_);

    createMenu();
    if (!loadFile(fileName_)) {
        fillDemoData();
        refreshAll();
    }
}

std::unique_ptr<RentalService> MainWindow::createService() {
    auto service = std::make_unique<RentalService>();
    service->addFinePolicy(std::make_unique<LateFinePolicy>());
    service->addFinePolicy(std::make_unique<DamageFinePolicy>());
    service->setPriceCalculator(std::make_unique<SeasonalPrice>(
        std::make_unique<ClientLevelDiscount>(std::make_unique<BasePrice>())));
    return service;
}

Date MainWindow::today() {
    const QDate date = QDate::currentDate();
    return Date(date.day(), date.month(), date.year());
}

void MainWindow::createMenu() {
    QMenu* fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction("&Open...", QKeySequence::Open, this, &MainWindow::openFile);
    fileMenu->addAction("&Save", QKeySequence::Save, this, &MainWindow::saveFile);
    fileMenu->addAction("Save &as...", QKeySequence::SaveAs, this, &MainWindow::saveFileAs);
    fileMenu->addSeparator();
    fileMenu->addAction("E&xit", QKeySequence::Quit, this, &QWidget::close);

    QMenu* reportMenu = menuBar()->addMenu("&Reports");
    reportMenu->addAction("&Statistics...", this, &MainWindow::showStatistics);
}

void MainWindow::fillDemoData() {
    service_->addEquipment(std::make_unique<Bicycle>("BIKE-001", "Stels Navigator 500", 600.0, 20));
    service_->addEquipment(std::make_unique<Bicycle>("BIKE-002", "Forward Sporting", 500.0, 18));
    service_->addEquipment(std::make_unique<Skis>("SKI-001", "Fischer RC4", 800.0, 170));
    service_->addEquipment(std::make_unique<Snowboard>("SNOW-001", "Burton Ripcord", 900.0, 155));
    service_->addEquipment(std::make_unique<Skates>("SKATE-001", "Bauer X-LP", 300.0, 42));

    service_->addClient(Client("CL-001", "Ivanov Ivan", "8 (913) 123-45-67", "5012 345678", ClientLevel::Vip));
    service_->addClient(Client("CL-002", "Petrova Maria", "+7 923 765 43 21", "5015 112233", ClientLevel::Loyal));
    service_->addClient(Client("CL-003", "Sidorov Alexey", "89139876543", "5019 445566"));

    const Date now = today();
    const std::size_t returned = service_->rentEquipment("CL-001", "SKI-001", now.addDays(-20), 7);
    service_->returnEquipment(returned, now.addDays(-11));
    service_->rentEquipment("CL-002", "BIKE-001", now.addDays(-1), 3);
    service_->rentEquipment("CL-001", "SKATE-001", now.addDays(-10), 5);
    for (int month = 1; month < now.getMonth(); ++month) {
        const std::size_t old = service_->rentEquipment("CL-003", "BIKE-002", Date(1, month, now.getYear()), 3 + month);
        service_->returnEquipment(old, Date(1, month, now.getYear()).addDays(3 + month));
    }
    service_->bookEquipment("CL-003", "SNOW-001", now.addDays(3), 5);
    service_->bookEquipment("CL-002", "SKI-001", now.addDays(10), 7);
    const std::size_t cancelled = service_->bookEquipment("CL-001", "BIKE-002", now.addDays(5), 2);
    service_->cancelBooking(cancelled);
}

void MainWindow::refreshInventory() {
    const auto& inventory = service_->getInventory();
    inventoryTable_->setRowCount(static_cast<int>(inventory.size()));
    for (int row = 0; row < static_cast<int>(inventory.size()); ++row) {
        const Equipment& item = *inventory[static_cast<std::size_t>(row)];
        inventoryTable_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(item.getId())));
        inventoryTable_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(item.getName())));
        inventoryTable_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(item.getType())));
        inventoryTable_->setItem(row, 3, new QTableWidgetItem(QString::number(item.getSizeParameter())));
        inventoryTable_->setItem(row, 4, new QTableWidgetItem(QString::number(item.getPricePerDay())));
        inventoryTable_->setItem(row, 5, new QTableWidgetItem(item.isAvailable() ? "available" : "rented"));
    }
    inventoryTable_->resizeColumnsToContents();
}

void MainWindow::refreshClients() {
    const auto& clients = service_->getClients();
    clientsTable_->setRowCount(static_cast<int>(clients.size()));
    for (int row = 0; row < static_cast<int>(clients.size()); ++row) {
        const Client& client = clients[static_cast<std::size_t>(row)];
        clientsTable_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(client.getId())));
        clientsTable_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(client.getFullName())));
        clientsTable_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(client.getPhone())));
        clientsTable_->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(client.getPassport())));
        clientsTable_->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(levelName(client.getLevel()))));
    }
    clientsTable_->resizeColumnsToContents();
}

void MainWindow::refreshContracts() {
    const Date now = today();
    const auto& contracts = service_->getContracts();
    contractsTable_->setRowCount(static_cast<int>(contracts.size()));
    for (int row = 0; row < static_cast<int>(contracts.size()); ++row) {
        const RentalContract& contract = contracts[static_cast<std::size_t>(row)];
        contractsTable_->setItem(row, 0, new QTableWidgetItem(QString::number(contract.getNumber())));
        contractsTable_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(contract.getClientId())));
        contractsTable_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(contract.getEquipmentId())));
        contractsTable_->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(contract.getStartDate().toString())));
        contractsTable_->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(contract.getEndDate().toString())));
        contractsTable_->setItem(row, 5, new QTableWidgetItem(QString::number(contract.getPrice())));
        if (contract.isClosed()) {
            contractsTable_->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(contract.getReturnDate().toString())));
            contractsTable_->setItem(row, 7, new QTableWidgetItem(QString::number(contract.getFine())));
            contractsTable_->setItem(row, 8, new QTableWidgetItem("closed"));
        } else if (contract.isOverdue(now)) {
            contractsTable_->setItem(row, 6, new QTableWidgetItem("-"));
            contractsTable_->setItem(row, 7, new QTableWidgetItem("-"));
            contractsTable_->setItem(row, 8, new QTableWidgetItem(
                QString("overdue %1 d.").arg(contract.overdueDays(now))));
            for (int column = 0; column < contractsTable_->columnCount(); ++column) {
                contractsTable_->item(row, column)->setBackground(QBrush(QColor(255, 210, 210)));
            }
        } else {
            contractsTable_->setItem(row, 6, new QTableWidgetItem("-"));
            contractsTable_->setItem(row, 7, new QTableWidgetItem("-"));
            contractsTable_->setItem(row, 8, new QTableWidgetItem("open"));
        }
    }
    contractsTable_->resizeColumnsToContents();
}

void MainWindow::refreshBookings() {
    const auto& bookings = service_->getBookings();
    bookingsTable_->setRowCount(static_cast<int>(bookings.size()));
    for (int row = 0; row < static_cast<int>(bookings.size()); ++row) {
        const Booking& booking = bookings[static_cast<std::size_t>(row)];
        bookingsTable_->setItem(row, 0, new QTableWidgetItem(QString::number(booking.getNumber())));
        bookingsTable_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(booking.getClientId())));
        bookingsTable_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(booking.getEquipmentId())));
        bookingsTable_->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(booking.getStartDate().toString())));
        bookingsTable_->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(booking.getEndDate().toString())));
        bookingsTable_->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(statusName(booking.getStatus()))));
    }
    bookingsTable_->resizeColumnsToContents();
}

void MainWindow::refreshStatus() {
    statusLabel_->setText(QString("File: %1   |   Equipment: %2   Clients: %3   Contracts: %4   "
                                  "Overdue: %5   |   Income: %6")
                              .arg(fileName_)
                              .arg(service_->getInventory().size())
                              .arg(service_->getClients().size())
                              .arg(service_->getContracts().size())
                              .arg(service_->overdueContracts(today()).size())
                              .arg(service_->totalIncome()));
}

void MainWindow::refreshAll() {
    refreshInventory();
    refreshClients();
    refreshContracts();
    refreshBookings();
    refreshStatus();
}

bool MainWindow::loadFile(const QString& fileName) {
    try {
        std::unique_ptr<RentalService> loaded = createService();
        Repository(fileName.toStdString()).load(*loaded);
        service_ = std::move(loaded);
        fileName_ = fileName;
        refreshAll();
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void MainWindow::openFile() {
    const QString fileName = QFileDialog::getOpenFileName(this, "Open data file", fileName_,
                                                          "Text files (*.txt);;All files (*)");
    if (fileName.isEmpty()) {
        return;
    }
    if (!loadFile(fileName)) {
        QMessageBox::warning(this, "Error", "Cannot load file " + fileName);
    }
}

void MainWindow::saveFile() {
    try {
        Repository(fileName_.toStdString()).save(*service_);
        statusBar()->showMessage("Saved to " + fileName_, 3000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Error", error.what());
    }
}

void MainWindow::saveFileAs() {
    const QString fileName = QFileDialog::getSaveFileName(this, "Save data file", fileName_,
                                                          "Text files (*.txt);;All files (*)");
    if (fileName.isEmpty()) {
        return;
    }
    fileName_ = fileName;
    saveFile();
    refreshStatus();
}

void MainWindow::showStatistics() {
    StatisticsDialog dialog(*service_, this);
    dialog.exec();
}
