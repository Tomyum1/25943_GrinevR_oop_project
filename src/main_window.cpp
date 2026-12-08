#include "main_window.h"
#include "price_calculator.h"
#include "bicycle.h"
#include "fine_policy.h"
#include "gui_helpers.h"
#include "rent_dialog.h"
#include "repository.h"
#include "return_dialog.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"
#include "statistics_dialog.h"

#include <QAction>
#include <QBrush>
#include <QCloseEvent>
#include <QColor>
#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QStyle>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolBar>
#include <QVBoxLayout>

#include <exception>

static const QColor OVERDUE_BACKGROUND(253, 226, 226);
static const QColor OVERDUE_TEXT(160, 30, 30);
static const QColor CLOSED_TEXT(130, 130, 130);
static const QColor RENTED_TEXT(180, 100, 0);
static const QColor AVAILABLE_TEXT(30, 120, 50);

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), service_(createService()), fileName_("rental_data.txt"),
      tabs_(new QTabWidget(this)), inventoryTable_(new QTableWidget(this)),
      clientsTable_(new QTableWidget(this)), contractsTable_(new QTableWidget(this)),
      bookingsTable_(new QTableWidget(this)),
      inventorySearch_(new QLineEdit(this)), typeFilter_(new QComboBox(this)),
      availabilityFilter_(new QComboBox(this)),
      contractSearch_(new QLineEdit(this)), contractFilter_(new QComboBox(this)),
      availableCard_(new QLabel(this)), openCard_(new QLabel(this)),
      overdueCard_(new QLabel(this)),
      statusLabel_(new QLabel(this)), rentAction_(nullptr), returnAction_(nullptr), bookAction_(nullptr),
      issueAction_(nullptr), cancelAction_(nullptr) {
    setWindowTitle("Прокат спортивного инвентаря [*]");
    resize(1180, 680);

    tabs_->addTab(createInventoryTab(), "Инвентарь");
    tabs_->addTab(createClientsTab(), "Клиенты");
    tabs_->addTab(createContractsTab(), "Договоры");
    tabs_->addTab(createBookingsTab(), "Брони");

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(12, 12, 12, 6);
    layout->setSpacing(10);
    layout->addWidget(createSummary());
    layout->addWidget(tabs_);
    setCentralWidget(central);
    statusBar()->addWidget(statusLabel_);

    createActions();
    if (!loadFile(fileName_)) {
        fillDemoData();
        refreshAll();
    }
    connect(tabs_, &QTabWidget::currentChanged, this, &MainWindow::updateActions);
    updateActions();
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
    return fromQDate(QDate::currentDate());
}

QWidget* MainWindow::createInventoryTab() {
    inventorySearch_->setPlaceholderText("Поиск по ID или названию");
    inventorySearch_->setClearButtonEnabled(true);
    typeFilter_->addItem("Все типы", "");
    typeFilter_->addItem("Велосипеды", "bicycle");
    typeFilter_->addItem("Лыжи", "skis");
    typeFilter_->addItem("Сноуборды", "snowboard");
    typeFilter_->addItem("Коньки", "skates");
    availabilityFilter_->addItem("Любой статус");
    availabilityFilter_->addItem("Свободен");
    availabilityFilter_->addItem("Выдан");

    inventoryTable_->setColumnCount(6);
    inventoryTable_->setHorizontalHeaderLabels({"ID", "Название", "Тип", "Размер", "Цена за сутки", "Статус"});
    inventoryTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    inventoryTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    inventoryTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    inventoryTable_->setAlternatingRowColors(true);
    inventoryTable_->setSortingEnabled(true);
    inventoryTable_->horizontalHeader()->setStretchLastSection(true);
    inventoryTable_->verticalHeader()->setVisible(false);

    auto* filters = new QHBoxLayout;
    filters->addWidget(inventorySearch_, 1);
    filters->addWidget(typeFilter_);
    filters->addWidget(availabilityFilter_);

    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->addLayout(filters);
    layout->addWidget(inventoryTable_);

    connect(inventorySearch_, &QLineEdit::textChanged, this, &MainWindow::refreshInventory);
    connect(typeFilter_, &QComboBox::currentIndexChanged, this, &MainWindow::refreshInventory);
    connect(availabilityFilter_, &QComboBox::currentIndexChanged, this, &MainWindow::refreshInventory);
    connect(inventoryTable_, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateActions);
    connect(inventoryTable_, &QTableWidget::cellDoubleClicked, this, &MainWindow::rentEquipment);
    return page;
}

QWidget* MainWindow::createClientsTab() {
    clientsTable_->setColumnCount(7);
    clientsTable_->setHorizontalHeaderLabels({"ID", "ФИО", "Уровень", "Телефон", "Паспорт", "Договоров", "Сейчас на руках"});
    clientsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    clientsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    clientsTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    clientsTable_->setAlternatingRowColors(true);
    clientsTable_->setSortingEnabled(true);
    clientsTable_->horizontalHeader()->setStretchLastSection(true);
    clientsTable_->verticalHeader()->setVisible(false);

    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->addWidget(clientsTable_);
    return page;
}

QWidget* MainWindow::createContractsTab() {
    contractSearch_->setPlaceholderText("Поиск по клиенту или инвентарю");
    contractSearch_->setClearButtonEnabled(true);
    contractFilter_->addItem("Все договоры");
    contractFilter_->addItem("Открытые");
    contractFilter_->addItem("Просроченные");
    contractFilter_->addItem("Закрытые");

    contractsTable_->setColumnCount(9);
    contractsTable_->setHorizontalHeaderLabels({"№", "Клиент", "Инвентарь", "Выдан", "Вернуть до",
                                                "Стоимость", "Возвращён", "Штраф", "Статус"});
    contractsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    contractsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    contractsTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    contractsTable_->setAlternatingRowColors(true);
    contractsTable_->setSortingEnabled(true);
    contractsTable_->horizontalHeader()->setStretchLastSection(true);
    contractsTable_->verticalHeader()->setVisible(false);

    auto* filters = new QHBoxLayout;
    filters->addWidget(contractSearch_, 1);
    filters->addWidget(contractFilter_);

    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->addLayout(filters);
    layout->addWidget(contractsTable_);

    connect(contractSearch_, &QLineEdit::textChanged, this, &MainWindow::refreshContracts);
    connect(contractFilter_, &QComboBox::currentIndexChanged, this, &MainWindow::refreshContracts);
    connect(contractsTable_, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateActions);
    connect(contractsTable_, &QTableWidget::cellDoubleClicked, this, &MainWindow::returnEquipment);
    return page;
}

QWidget* MainWindow::createBookingsTab() {
    bookingsTable_->setColumnCount(7);
    bookingsTable_->setHorizontalHeaderLabels({"№", "Клиент", "Инвентарь", "С", "По", "Стоимость", "Статус"});
    bookingsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bookingsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    bookingsTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    bookingsTable_->setAlternatingRowColors(true);
    bookingsTable_->setSortingEnabled(true);
    bookingsTable_->horizontalHeader()->setStretchLastSection(true);
    bookingsTable_->verticalHeader()->setVisible(false);

    bookingsTable_->setContextMenuPolicy(Qt::CustomContextMenu);

    auto* hint = new QLabel("Правый клик по брони: выдать или отменить. Двойной клик: выдать.", this);
    hint->setStyleSheet("color: #6b7280;");

    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->addWidget(hint);
    layout->addWidget(bookingsTable_);

    connect(bookingsTable_, &QTableWidget::customContextMenuRequested, this, &MainWindow::showBookingMenu);
    connect(bookingsTable_, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateActions);
    connect(bookingsTable_, &QTableWidget::cellDoubleClicked, this, &MainWindow::issueBooking);
    return page;
}

QWidget* MainWindow::createSummary() {
    auto* summary = new QWidget(this);
    auto* layout = new QHBoxLayout(summary);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);
    for (QLabel* card : {availableCard_, openCard_, overdueCard_}) {
        card->setObjectName("card");
        card->setTextFormat(Qt::RichText);
        layout->addWidget(card, 1);
    }
    overdueCard_->setObjectName("alertCard");
    return summary;
}

void MainWindow::createActions() {
    QStyle* appStyle = style();
    rentAction_ = new QAction(appStyle->standardIcon(QStyle::SP_ArrowForward), "Оформить выдачу", this);
    rentAction_->setShortcut(QKeySequence("Ctrl+R"));
    returnAction_ = new QAction(appStyle->standardIcon(QStyle::SP_ArrowBack), "Принять возврат", this);
    returnAction_->setShortcut(QKeySequence("Ctrl+B"));
    auto* openAction = new QAction(appStyle->standardIcon(QStyle::SP_DialogOpenButton), "Открыть...", this);
    openAction->setShortcut(QKeySequence::Open);
    auto* saveAction = new QAction(appStyle->standardIcon(QStyle::SP_DialogSaveButton), "Сохранить", this);
    saveAction->setShortcut(QKeySequence::Save);
    auto* saveAsAction = new QAction("Сохранить как...", this);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    auto* exitAction = new QAction("Выход", this);
    exitAction->setShortcut(QKeySequence::Quit);

    connect(rentAction_, &QAction::triggered, this, &MainWindow::rentEquipment);
    connect(returnAction_, &QAction::triggered, this, &MainWindow::returnEquipment);

    bookAction_ = new QAction(appStyle->standardIcon(QStyle::SP_FileDialogDetailedView), "Забронировать", this);
    bookAction_->setShortcut(QKeySequence("Ctrl+K"));
    issueAction_ = new QAction(appStyle->standardIcon(QStyle::SP_DialogApplyButton), "Выдать по брони", this);
    cancelAction_ = new QAction(appStyle->standardIcon(QStyle::SP_DialogCancelButton), "Отменить бронь", this);
    auto* statisticsAction = new QAction(appStyle->standardIcon(QStyle::SP_FileDialogInfoView), "Статистика", this);
    statisticsAction->setShortcut(QKeySequence("Ctrl+T"));
    connect(bookAction_, &QAction::triggered, this, &MainWindow::bookEquipment);
    connect(issueAction_, &QAction::triggered, this, &MainWindow::issueBooking);
    connect(cancelAction_, &QAction::triggered, this, &MainWindow::cancelBooking);
    connect(statisticsAction, &QAction::triggered, this, &MainWindow::showStatistics);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveFileAs);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu* fileMenu = menuBar()->addMenu("&Файл");
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);
    QMenu* rentMenu = menuBar()->addMenu("&Прокат");
    rentMenu->addAction(rentAction_);
    rentMenu->addAction(returnAction_);
    rentMenu->addSeparator();
    rentMenu->addAction(bookAction_);
    rentMenu->addAction(issueAction_);
    rentMenu->addAction(cancelAction_);
    QMenu* reportMenu = menuBar()->addMenu("&Отчёты");
    reportMenu->addAction(statisticsAction);

    QToolBar* toolBar = addToolBar("Действия");
    toolBar->setMovable(false);
    toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    toolBar->addAction(rentAction_);
    toolBar->addAction(returnAction_);
    toolBar->addAction(bookAction_);
    toolBar->addSeparator();
    toolBar->addAction(statisticsAction);
}

void MainWindow::fillDemoData() {
    service_->addEquipment(std::make_unique<Bicycle>("BIKE-001", "Stels Navigator 500", 600.0, 20));
    service_->addEquipment(std::make_unique<Bicycle>("BIKE-002", "Forward Sporting 2.0", 500.0, 18));
    service_->addEquipment(std::make_unique<Skis>("SKI-001", "Fischer RC4", 800.0, 170));
    service_->addEquipment(std::make_unique<Skis>("SKI-002", "Atomic Redster", 750.0, 160));
    service_->addEquipment(std::make_unique<Snowboard>("SNOW-001", "Burton Ripcord", 900.0, 155));
    service_->addEquipment(std::make_unique<Skates>("SKATE-001", "Bauer X-LP", 300.0, 42));
    service_->addEquipment(std::make_unique<Skates>("SKATE-002", "CCM Tacks", 350.0, 39));

    service_->addClient(Client("CL-001", "Иванов Иван Петрович", "8 (913) 123-45-67", "5012 345678", ClientLevel::Vip));
    service_->addClient(Client("CL-002", "Петрова Мария Сергеевна", "+7 923 765 43 21", "5015 112233", ClientLevel::Loyal));
    service_->addClient(Client("CL-003", "Сидоров Алексей Олегович", "89139876543", "5019 445566"));

    const Date now = today();
    for (int month = 1; month < now.getMonth(); ++month) {
        const Date start(1, month, now.getYear());
        const std::size_t old = service_->rentEquipment("CL-003", "BIKE-002", start, 3 + month);
        service_->returnEquipment(old, start.addDays(3 + month));
        const std::size_t skates = service_->rentEquipment("CL-002", "SKATE-002", start.addDays(10), 2);
        service_->returnEquipment(skates, start.addDays(12));
    }
    const std::size_t returned = service_->rentEquipment("CL-001", "SKI-001", now.addDays(-20), 7);
    service_->returnEquipment(returned, now.addDays(-11));
    service_->rentEquipment("CL-002", "BIKE-001", now.addDays(-1), 3);
    service_->rentEquipment("CL-001", "SKATE-001", now.addDays(-10), 5);
    service_->rentEquipment("CL-003", "SNOW-001", now, 2);

    service_->bookEquipment("CL-003", "SNOW-001", now.addDays(3), 5);
    service_->bookEquipment("CL-002", "SKI-001", now.addDays(10), 7);
    const std::size_t cancelled = service_->bookEquipment("CL-001", "BIKE-002", now.addDays(5), 2);
    service_->cancelBooking(cancelled);
}

void MainWindow::refreshInventory() {
    const QString search = inventorySearch_->text().trimmed();
    const std::string type = typeFilter_->currentData().toString().toStdString();
    const int availability = availabilityFilter_->currentIndex();

    inventoryTable_->setSortingEnabled(false);
    inventoryTable_->setRowCount(0);
    for (const auto& item : service_->getInventory()) {
        if (!type.empty() && item->getType() != type) {
            continue;
        }
        if ((availability == 1 && !item->isAvailable()) || (availability == 2 && item->isAvailable())) {
            continue;
        }
        if (!search.isEmpty() && !toQString(item->getId()).contains(search, Qt::CaseInsensitive) &&
                !toQString(item->getName()).contains(search, Qt::CaseInsensitive)) {
            continue;
        }

        const int row = inventoryTable_->rowCount();
        inventoryTable_->insertRow(row);
        inventoryTable_->setItem(row, 0, new QTableWidgetItem(toQString(item->getId())));
        inventoryTable_->setItem(row, 1, new QTableWidgetItem(toQString(item->getName())));
        inventoryTable_->setItem(row, 2, new QTableWidgetItem(typeTitle(item->getType())));
        inventoryTable_->setItem(row, 3, new QTableWidgetItem(sizeTitle(item->getType(), item->getSizeParameter())));
        auto* price = new QTableWidgetItem;
        price->setData(Qt::DisplayRole, item->getPricePerDay());
        price->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        inventoryTable_->setItem(row, 4, price);
        auto* status = new QTableWidgetItem(item->isAvailable() ? "свободен" : "выдан");
        status->setForeground(QBrush(item->isAvailable() ? AVAILABLE_TEXT : RENTED_TEXT));
        inventoryTable_->setItem(row, 5, status);
    }
    inventoryTable_->setSortingEnabled(true);
    inventoryTable_->resizeColumnsToContents();
}

void MainWindow::refreshClients() {
    clientsTable_->setSortingEnabled(false);
    clientsTable_->setRowCount(0);
    for (const Client& client : service_->getClients()) {
        int active = 0;
        const auto numbers = service_->clientContracts(client.getId());
        for (std::size_t number : numbers) {
            if (!service_->findContract(number).isClosed()) {
                ++active;
            }
        }

        const int row = clientsTable_->rowCount();
        clientsTable_->insertRow(row);
        clientsTable_->setItem(row, 0, new QTableWidgetItem(toQString(client.getId())));
        clientsTable_->setItem(row, 1, new QTableWidgetItem(toQString(client.getFullName())));
        auto* level = new QTableWidgetItem(levelTitle(client.getLevel()));
        if (client.getLevel() == ClientLevel::Vip) {
            level->setForeground(QBrush(QColor(124, 58, 237)));
        }
        clientsTable_->setItem(row, 2, level);
        clientsTable_->setItem(row, 3, new QTableWidgetItem(toQString(client.getPhone())));
        clientsTable_->setItem(row, 4, new QTableWidgetItem(toQString(client.getPassport())));
        auto* total = new QTableWidgetItem;
        total->setData(Qt::DisplayRole, static_cast<int>(numbers.size()));
        clientsTable_->setItem(row, 5, total);
        auto* current = new QTableWidgetItem;
        current->setData(Qt::DisplayRole, active);
        clientsTable_->setItem(row, 6, current);
    }
    clientsTable_->setSortingEnabled(true);
    clientsTable_->resizeColumnsToContents();
}

void MainWindow::refreshContracts() {
    const Date now = today();
    const QString search = contractSearch_->text().trimmed();
    const int filter = contractFilter_->currentIndex();

    contractsTable_->setSortingEnabled(false);
    contractsTable_->setRowCount(0);
    for (const RentalContract& contract : service_->getContracts()) {
        const bool overdue = contract.isOverdue(now);
        if ((filter == 1 && contract.isClosed()) || (filter == 2 && !overdue) ||
                (filter == 3 && !contract.isClosed())) {
            continue;
        }
        const QString clientName = toQString(service_->findClient(contract.getClientId()).getFullName());
        const QString equipmentName = toQString(service_->findEquipment(contract.getEquipmentId()).getName());
        if (!search.isEmpty() && !clientName.contains(search, Qt::CaseInsensitive) &&
                !equipmentName.contains(search, Qt::CaseInsensitive) &&
                !toQString(contract.getEquipmentId()).contains(search, Qt::CaseInsensitive)) {
            continue;
        }

        const int row = contractsTable_->rowCount();
        contractsTable_->insertRow(row);
        auto* number = new QTableWidgetItem;
        number->setData(Qt::DisplayRole, static_cast<int>(contract.getNumber()));
        contractsTable_->setItem(row, 0, number);
        contractsTable_->setItem(row, 1, new QTableWidgetItem(clientName));
        contractsTable_->setItem(row, 2, new QTableWidgetItem(equipmentName));
        contractsTable_->setItem(row, 3, new QTableWidgetItem(toQString(contract.getStartDate().toString())));
        contractsTable_->setItem(row, 4, new QTableWidgetItem(toQString(contract.getEndDate().toString())));
        auto* price = new QTableWidgetItem;
        price->setData(Qt::DisplayRole, contract.getPrice());
        contractsTable_->setItem(row, 5, price);

        if (contract.isClosed()) {
            contractsTable_->setItem(row, 6, new QTableWidgetItem(toQString(contract.getReturnDate().toString())));
            auto* fine = new QTableWidgetItem;
            fine->setData(Qt::DisplayRole, contract.getFine());
            contractsTable_->setItem(row, 7, fine);
            contractsTable_->setItem(row, 8, new QTableWidgetItem("закрыт"));
            for (int column = 0; column < contractsTable_->columnCount(); ++column) {
                contractsTable_->item(row, column)->setForeground(QBrush(CLOSED_TEXT));
            }
        } else if (overdue) {
            contractsTable_->setItem(row, 6, new QTableWidgetItem("—"));
            contractsTable_->setItem(row, 7, new QTableWidgetItem("—"));
            contractsTable_->setItem(row, 8, new QTableWidgetItem(
                QString("просрочен на %1 дн.").arg(contract.overdueDays(now))));
            for (int column = 0; column < contractsTable_->columnCount(); ++column) {
                contractsTable_->item(row, column)->setBackground(QBrush(OVERDUE_BACKGROUND));
                contractsTable_->item(row, column)->setForeground(QBrush(OVERDUE_TEXT));
            }
        } else {
            contractsTable_->setItem(row, 6, new QTableWidgetItem("—"));
            contractsTable_->setItem(row, 7, new QTableWidgetItem("—"));
            contractsTable_->setItem(row, 8, new QTableWidgetItem("открыт"));
        }
    }
    contractsTable_->setSortingEnabled(true);
    contractsTable_->sortByColumn(0, Qt::DescendingOrder);
    contractsTable_->resizeColumnsToContents();
}

void MainWindow::refreshBookings() {
    bookingsTable_->setSortingEnabled(false);
    bookingsTable_->setRowCount(0);
    for (const Booking& booking : service_->getBookings()) {
        const int row = bookingsTable_->rowCount();
        bookingsTable_->insertRow(row);
        auto* number = new QTableWidgetItem;
        number->setData(Qt::DisplayRole, static_cast<int>(booking.getNumber()));
        bookingsTable_->setItem(row, 0, number);
        bookingsTable_->setItem(row, 1, new QTableWidgetItem(toQString(service_->findClient(booking.getClientId()).getFullName())));
        bookingsTable_->setItem(row, 2, new QTableWidgetItem(toQString(service_->findEquipment(booking.getEquipmentId()).getName())));
        bookingsTable_->setItem(row, 3, new QTableWidgetItem(toQString(booking.getStartDate().toString())));
        bookingsTable_->setItem(row, 4, new QTableWidgetItem(toQString(booking.getEndDate().toString())));
        auto* price = new QTableWidgetItem;
        price->setData(Qt::DisplayRole, service_->quotePrice(booking.getClientId(), booking.getEquipmentId(),
                                                             booking.getStartDate(), booking.getDays()));
        bookingsTable_->setItem(row, 5, price);

        QString status = "активна";
        QColor color(29, 78, 216);
        if (booking.getStatus() == BookingStatus::Issued) {
            status = "выдана";
            color = CLOSED_TEXT;
        } else if (booking.getStatus() == BookingStatus::Cancelled) {
            status = "отменена";
            color = CLOSED_TEXT;
        } else if (booking.getStartDate() < today()) {
            status = "клиент не пришёл";
            color = OVERDUE_TEXT;
        }
        for (int column = 0; column < 6; ++column) {
            if (booking.getStatus() != BookingStatus::Active) {
                bookingsTable_->item(row, column)->setForeground(QBrush(CLOSED_TEXT));
            }
        }
        auto* statusItem = new QTableWidgetItem(status);
        statusItem->setForeground(QBrush(color));
        bookingsTable_->setItem(row, 6, statusItem);
    }
    bookingsTable_->setSortingEnabled(true);
    bookingsTable_->sortByColumn(3, Qt::AscendingOrder);
    bookingsTable_->resizeColumnsToContents();
}

void MainWindow::refreshSummary() {
    int available = 0;
    for (const auto& item : service_->getInventory()) {
        if (item->isAvailable()) {
            ++available;
        }
    }
    int open = 0;
    for (const RentalContract& contract : service_->getContracts()) {
        if (!contract.isClosed()) {
            ++open;
        }
    }
    const auto overdue = service_->overdueContracts(today()).size();

    const QString card("<div style='font-size:11px; color:#6b7280;'>%1</div>"
                       "<div style='font-size:22px; font-weight:600;'>%2</div>");
    availableCard_->setText(card.arg("Свободно инвентаря")
                                .arg(QString("%1 из %2").arg(available).arg(service_->getInventory().size())));
    openCard_->setText(card.arg("Открытых договоров").arg(open));
    overdueCard_->setText(card.arg("Просрочено").arg(overdue));
    overdueCard_->setProperty("alert", overdue > 0);
    overdueCard_->style()->unpolish(overdueCard_);
    overdueCard_->style()->polish(overdueCard_);

    statusLabel_->setText(QString("Файл: %1   ·   Клиентов: %2   ·   Сегодня: %3")
                              .arg(fileName_)
                              .arg(service_->getClients().size())
                              .arg(QDate::currentDate().toString("dd.MM.yyyy")));
}

void MainWindow::refreshAll() {
    refreshInventory();
    refreshClients();
    refreshContracts();
    refreshBookings();
    refreshSummary();
    updateActions();
}

void MainWindow::markChanged() {
    setWindowModified(true);
    refreshAll();
}

QString MainWindow::selectedEquipmentId() const {
    const auto rows = inventoryTable_->selectionModel()->selectedRows();
    if (rows.isEmpty()) {
        return QString();
    }
    return inventoryTable_->item(rows.first().row(), 0)->text();
}

std::size_t MainWindow::selectedContract() const {
    const auto rows = contractsTable_->selectionModel()->selectedRows();
    if (rows.isEmpty()) {
        return 0;
    }
    return static_cast<std::size_t>(contractsTable_->item(rows.first().row(), 0)->data(Qt::DisplayRole).toInt());
}

std::size_t MainWindow::selectedBooking() const {
    const auto rows = bookingsTable_->selectionModel()->selectedRows();
    if (rows.isEmpty()) {
        return 0;
    }
    return static_cast<std::size_t>(bookingsTable_->item(rows.first().row(), 0)->data(Qt::DisplayRole).toInt());
}

void MainWindow::updateActions() {
    const std::size_t contract = selectedContract();
    returnAction_->setEnabled(contract == 0 || !service_->findContract(contract).isClosed());

    const std::size_t booking = selectedBooking();
    const bool activeBooking = booking != 0 && service_->findBooking(booking).isActive();
    issueAction_->setEnabled(activeBooking);
    cancelAction_->setEnabled(activeBooking);
}

void MainWindow::showBookingMenu(const QPoint& position) {
    if (bookingsTable_->itemAt(position) == nullptr) {
        return;
    }
    bookingsTable_->selectRow(bookingsTable_->itemAt(position)->row());
    QMenu menu(this);
    menu.addAction(issueAction_);
    menu.addAction(cancelAction_);
    menu.exec(bookingsTable_->viewport()->mapToGlobal(position));
}

void MainWindow::rentEquipment() {
    if (service_->getClients().empty()) {
        QMessageBox::information(this, "Выдача", "Сначала добавьте хотя бы одного клиента.");
        return;
    }
    RentDialog dialog(*service_, RentMode::Rent, selectedEquipmentId(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        const std::size_t number = service_->rentEquipment(dialog.getClientId(), dialog.getEquipmentId(),
                                                           dialog.getStartDate(), dialog.getDays());
        markChanged();
        statusBar()->showMessage(QString("Оформлен договор №%1").arg(number), 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::returnEquipment() {
    std::size_t number = selectedContract();
    if (number == 0 || service_->findContract(number).isClosed()) {
        tabs_->setCurrentIndex(2);
        contractFilter_->setCurrentIndex(1);
        QMessageBox::information(this, "Возврат", "Выберите открытый договор в таблице и нажмите «Принять возврат» "
                                                  "или дважды щёлкните по строке.");
        return;
    }
    ReturnDialog dialog(*service_, number, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        const double fine = service_->returnEquipment(number, dialog.getReturnDate(), dialog.getDamage());
        markChanged();
        statusBar()->showMessage(QString("Договор №%1 закрыт, штраф %2").arg(number).arg(money(fine)), 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::bookEquipment() {
    if (service_->getClients().empty()) {
        QMessageBox::information(this, "Бронирование", "Сначала добавьте хотя бы одного клиента.");
        return;
    }
    RentDialog dialog(*service_, RentMode::Book, selectedEquipmentId(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        const std::size_t number = service_->bookEquipment(dialog.getClientId(), dialog.getEquipmentId(),
                                                           dialog.getStartDate(), dialog.getDays());
        markChanged();
        tabs_->setCurrentIndex(3);
        statusBar()->showMessage(QString("Создана бронь №%1").arg(number), 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::issueBooking() {
    const std::size_t number = selectedBooking();
    if (number == 0 || !service_->findBooking(number).isActive()) {
        return;
    }
    const Booking& booking = service_->findBooking(number);
    const auto answer = QMessageBox::question(this, "Выдача по брони",
        QString("Выдать «%1» клиенту %2 по брони №%3?")
            .arg(toQString(service_->findEquipment(booking.getEquipmentId()).getName()))
            .arg(toQString(service_->findClient(booking.getClientId()).getFullName()))
            .arg(number));
    if (answer != QMessageBox::Yes) {
        return;
    }
    try {
        const std::size_t contract = service_->issueBooking(number);
        markChanged();
        statusBar()->showMessage(QString("По брони №%1 оформлен договор №%2").arg(number).arg(contract), 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::cancelBooking() {
    const std::size_t number = selectedBooking();
    if (number == 0) {
        return;
    }
    if (QMessageBox::question(this, "Отмена брони", QString("Отменить бронь №%1?").arg(number)) != QMessageBox::Yes) {
        return;
    }
    try {
        service_->cancelBooking(number);
        markChanged();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::showStatistics() {
    StatisticsDialog dialog(*service_, this);
    dialog.exec();
}

bool MainWindow::loadFile(const QString& fileName) {
    try {
        std::unique_ptr<RentalService> loaded = createService();
        Repository(fileName.toStdString()).load(*loaded);
        service_ = std::move(loaded);
        fileName_ = fileName;
        setWindowModified(false);
        refreshAll();
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool MainWindow::askToSave() {
    if (!isWindowModified()) {
        return true;
    }
    const auto answer = QMessageBox::question(this, "Несохранённые изменения", "Сохранить изменения в файл?",
                                              QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if (answer == QMessageBox::Save) {
        return saveFile();
    }
    return answer == QMessageBox::Discard;
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (askToSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::openFile() {
    if (!askToSave()) {
        return;
    }
    const QString fileName = QFileDialog::getOpenFileName(this, "Открыть файл данных", fileName_,
                                                          "Текстовые файлы (*.txt);;Все файлы (*)");
    if (fileName.isEmpty()) {
        return;
    }
    if (!loadFile(fileName)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось загрузить файл " + fileName);
    }
}

bool MainWindow::saveFile() {
    try {
        Repository(fileName_.toStdString()).save(*service_);
        setWindowModified(false);
        statusBar()->showMessage("Сохранено в " + fileName_, 3000);
        return true;
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
        return false;
    }
}

bool MainWindow::saveFileAs() {
    const QString fileName = QFileDialog::getSaveFileName(this, "Сохранить файл данных", fileName_,
                                                          "Текстовые файлы (*.txt);;Все файлы (*)");
    if (fileName.isEmpty()) {
        return false;
    }
    fileName_ = fileName;
    refreshSummary();
    return saveFile();
}
