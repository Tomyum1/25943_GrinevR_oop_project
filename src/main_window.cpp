#include "main_window.h"
#include "price_calculator.h"
#include "bicycle.h"
#include "client_dialog.h"
#include "equipment_dialog.h"
#include "equipment_factory.h"
#include "fine_policy.h"
#include "gui_helpers.h"
#include "rental_error.h"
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
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QStatusBar>
#include <QStyle>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolBar>
#include <QVBoxLayout>

#include <exception>
#include <utility>

static const QColor OVERDUE_BACKGROUND(253, 226, 226);
static const QColor OVERDUE_TEXT(160, 30, 30);
static const QColor CLOSED_TEXT(130, 130, 130);
static const QColor RENTED_TEXT(180, 100, 0);
static const QColor AVAILABLE_TEXT(30, 120, 50);
static const QColor BOOKED_TEXT(29, 78, 216);
static const QColor VIP_TEXT(124, 58, 237);

static int addRow(QTableWidget* table) {
    const int row = table->rowCount();
    table->insertRow(row);
    return row;
}

static void setText(QTableWidget* table, int row, int column, const QString& text) {
    table->setItem(row, column, new QTableWidgetItem(text));
}

static void setNumber(QTableWidget* table, int row, int column, double value) {
    auto* item = new QTableWidgetItem;
    item->setData(Qt::DisplayRole, value);
    item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    table->setItem(row, column, item);
}

static void setCellColor(QTableWidget* table, int row, int column, const QColor& color) {
    table->item(row, column)->setForeground(QBrush(color));
}

static void setRowColor(QTableWidget* table, int row, const QColor& color) {
    for (int column = 0; column < table->columnCount(); ++column) {
        setCellColor(table, row, column, color);
    }
}

static void setRowBackground(QTableWidget* table, int row, const QColor& color) {
    for (int column = 0; column < table->columnCount(); ++column) {
        table->item(row, column)->setBackground(QBrush(color));
    }
}

static QString cardText(const QString& title, const QString& value) {
    return "<div style='font-size:11px; color:#6b7280;'>" + title + "</div>"
           "<div style='font-size:22px; font-weight:600;'>" + value + "</div>";
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), service_(createService()), fileName_("rental_data.txt") {
    setWindowTitle("Прокат спортивного инвентаря [*]");
    resize(1180, 680);

    createActions();

    tabs_ = new QTabWidget(this);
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

    statusLabel_ = new QLabel(this);
    statusBar()->addWidget(statusLabel_);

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

void MainWindow::setupTable(QTableWidget* table, const QStringList& headers) {
    table->setColumnCount(static_cast<int>(headers.size()));
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setSortingEnabled(true);
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->setVisible(false);
}

QWidget* MainWindow::createInventoryTab() {
    auto* addButton = new QPushButton("Добавить", this);
    auto* editButton = new QPushButton("Изменить", this);
    auto* removeButton = new QPushButton("Удалить", this);
    auto* buttons = new QHBoxLayout;
    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(removeButton);
    buttons->addStretch();

    inventorySearch_ = new QLineEdit(this);
    inventorySearch_->setPlaceholderText("Поиск по ID или названию");
    inventorySearch_->setClearButtonEnabled(true);

    typeFilter_ = new QComboBox(this);
    typeFilter_->addItem("Все типы", "");
    typeFilter_->addItem("Велосипеды", "bicycle");
    typeFilter_->addItem("Лыжи", "skis");
    typeFilter_->addItem("Сноуборды", "snowboard");
    typeFilter_->addItem("Коньки", "skates");

    availabilityFilter_ = new QComboBox(this);
    availabilityFilter_->addItem("Любой статус");
    availabilityFilter_->addItem("Свободен");
    availabilityFilter_->addItem("Выдан");

    inventoryTable_ = new QTableWidget(this);
    setupTable(inventoryTable_, {"ID", "Название", "Тип", "Размер", "Цена за сутки", "Статус"});

    auto* filters = new QHBoxLayout;
    filters->addWidget(inventorySearch_, 1);
    filters->addWidget(typeFilter_);
    filters->addWidget(availabilityFilter_);

    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->addLayout(buttons);
    layout->addLayout(filters);
    layout->addWidget(inventoryTable_);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addEquipment);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editEquipment);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeEquipment);

    connect(inventorySearch_, &QLineEdit::textChanged, this, &MainWindow::refreshInventory);
    connect(typeFilter_, &QComboBox::currentIndexChanged, this, &MainWindow::refreshInventory);
    connect(availabilityFilter_, &QComboBox::currentIndexChanged, this, &MainWindow::refreshInventory);
    connect(inventoryTable_, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateActions);
    connect(inventoryTable_, &QTableWidget::cellDoubleClicked, this, &MainWindow::rentEquipment);
    return page;
}

QWidget* MainWindow::createClientsTab() {
    auto* addButton = new QPushButton("Добавить", this);
    auto* editButton = new QPushButton("Изменить", this);
    auto* removeButton = new QPushButton("Удалить", this);
    auto* buttons = new QHBoxLayout;
    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(removeButton);
    buttons->addStretch();

    clientsTable_ = new QTableWidget(this);
    setupTable(clientsTable_, {"ID", "ФИО", "Уровень", "Телефон", "Паспорт", "Договоров", "Сейчас на руках"});

    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->addLayout(buttons);
    layout->addWidget(clientsTable_);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addClient);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editClient);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeClient);
    connect(clientsTable_, &QTableWidget::cellDoubleClicked, this, &MainWindow::editClient);
    return page;
}

QWidget* MainWindow::createContractsTab() {
    contractSearch_ = new QLineEdit(this);
    contractSearch_->setPlaceholderText("Поиск по клиенту или инвентарю");
    contractSearch_->setClearButtonEnabled(true);

    contractFilter_ = new QComboBox(this);
    contractFilter_->addItem("Все договоры");
    contractFilter_->addItem("Открытые");
    contractFilter_->addItem("Просроченные");
    contractFilter_->addItem("Закрытые");

    contractsTable_ = new QTableWidget(this);
    setupTable(contractsTable_, {"№", "Клиент", "Инвентарь", "Выдан", "Вернуть до", "Стоимость",
                                 "Возвращён", "Штраф", "Статус"});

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
    bookingsTable_ = new QTableWidget(this);
    setupTable(bookingsTable_, {"№", "Клиент", "Инвентарь", "С", "По", "Стоимость", "Статус"});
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
    availableCard_ = new QLabel(this);
    availableCard_->setObjectName("card");
    openCard_ = new QLabel(this);
    openCard_->setObjectName("card");
    overdueCard_ = new QLabel(this);
    overdueCard_->setObjectName("card");

    auto* summary = new QWidget(this);
    auto* layout = new QHBoxLayout(summary);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);
    layout->addWidget(availableCard_);
    layout->addWidget(openCard_);
    layout->addWidget(overdueCard_);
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

    QIcon bookIcon = appStyle->standardIcon(QStyle::SP_FileDialogDetailedView);
    bookAction_ = new QAction(bookIcon, "Забронировать", this);
    bookAction_->setShortcut(QKeySequence("Ctrl+K"));
    QIcon issueIcon = appStyle->standardIcon(QStyle::SP_DialogApplyButton);
    issueAction_ = new QAction(issueIcon, "Выдать по брони", this);
    QIcon cancelIcon = appStyle->standardIcon(QStyle::SP_DialogCancelButton);
    cancelAction_ = new QAction(cancelIcon, "Отменить бронь", this);
    QIcon statisticsIcon = appStyle->standardIcon(QStyle::SP_FileDialogInfoView);
    auto* statisticsAction = new QAction(statisticsIcon, "Статистика", this);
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

    service_->addClient(Client("CL-001", "Иванов Иван Петрович", "8 (913) 123-45-67", "5012 345678",
                               ClientLevel::Vip));
    service_->addClient(Client("CL-002", "Петрова Мария Сергеевна", "+7 923 765 43 21", "5015 112233",
                               ClientLevel::Loyal));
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

        const int row = addRow(inventoryTable_);
        setText(inventoryTable_, row, 0, toQString(item->getId()));
        setText(inventoryTable_, row, 1, toQString(item->getName()));
        setText(inventoryTable_, row, 2, typeTitle(item->getType()));
        setText(inventoryTable_, row, 3, sizeTitle(item->getType(), item->getSizeParameter()));
        setNumber(inventoryTable_, row, 4, item->getPricePerDay());
        if (item->isAvailable()) {
            setText(inventoryTable_, row, 5, "свободен");
            setCellColor(inventoryTable_, row, 5, AVAILABLE_TEXT);
        } else {
            setText(inventoryTable_, row, 5, "выдан");
            setCellColor(inventoryTable_, row, 5, RENTED_TEXT);
        }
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

        const int row = addRow(clientsTable_);
        setText(clientsTable_, row, 0, toQString(client.getId()));
        setText(clientsTable_, row, 1, toQString(client.getFullName()));
        setText(clientsTable_, row, 2, levelTitle(client.getLevel()));
        setText(clientsTable_, row, 3, toQString(client.getPhone()));
        setText(clientsTable_, row, 4, toQString(client.getPassport()));
        setNumber(clientsTable_, row, 5, static_cast<double>(numbers.size()));
        setNumber(clientsTable_, row, 6, active);
        if (client.getLevel() == ClientLevel::Vip) {
            setCellColor(clientsTable_, row, 2, VIP_TEXT);
        }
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

        const int row = addRow(contractsTable_);
        setNumber(contractsTable_, row, 0, static_cast<double>(contract.getNumber()));
        setText(contractsTable_, row, 1, clientName);
        setText(contractsTable_, row, 2, equipmentName);
        setText(contractsTable_, row, 3, toQString(contract.getStartDate().toString()));
        setText(contractsTable_, row, 4, toQString(contract.getEndDate().toString()));
        setNumber(contractsTable_, row, 5, contract.getPrice());
        if (contract.isClosed()) {
            setText(contractsTable_, row, 6, toQString(contract.getReturnDate().toString()));
            setNumber(contractsTable_, row, 7, contract.getFine());
            setText(contractsTable_, row, 8, "закрыт");
            setRowColor(contractsTable_, row, CLOSED_TEXT);
        } else if (overdue) {
            setText(contractsTable_, row, 6, "—");
            setText(contractsTable_, row, 7, "—");
            setText(contractsTable_, row, 8, QString("просрочен на %1 дн.").arg(contract.overdueDays(now)));
            setRowColor(contractsTable_, row, OVERDUE_TEXT);
            setRowBackground(contractsTable_, row, OVERDUE_BACKGROUND);
        } else {
            setText(contractsTable_, row, 6, "—");
            setText(contractsTable_, row, 7, "—");
            setText(contractsTable_, row, 8, "открыт");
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
        QString status = "активна";
        QColor color = BOOKED_TEXT;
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
        const Client& client = service_->findClient(booking.getClientId());
        const Equipment& equipment = service_->findEquipment(booking.getEquipmentId());
        const double price = service_->quotePrice(booking.getClientId(), booking.getEquipmentId(),
                                                  booking.getStartDate(), booking.getDays());

        const int row = addRow(bookingsTable_);
        setNumber(bookingsTable_, row, 0, static_cast<double>(booking.getNumber()));
        setText(bookingsTable_, row, 1, toQString(client.getFullName()));
        setText(bookingsTable_, row, 2, toQString(equipment.getName()));
        setText(bookingsTable_, row, 3, toQString(booking.getStartDate().toString()));
        setText(bookingsTable_, row, 4, toQString(booking.getEndDate().toString()));
        setNumber(bookingsTable_, row, 5, price);
        setText(bookingsTable_, row, 6, status);
        if (!booking.isActive()) {
            setRowColor(bookingsTable_, row, CLOSED_TEXT);
        }
        setCellColor(bookingsTable_, row, 6, color);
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
    const int total = static_cast<int>(service_->getInventory().size());
    const int overdue = static_cast<int>(service_->overdueContracts(today()).size());

    availableCard_->setText(cardText("Свободно инвентаря", QString("%1 из %2").arg(available).arg(total)));
    openCard_->setText(cardText("Открытых договоров", QString::number(open)));
    overdueCard_->setText(cardText("Просрочено", QString::number(overdue)));
    if (overdue > 0) {
        overdueCard_->setStyleSheet("background: #fef2f2; border-color: #fca5a5; color: #991b1b;");
    } else {
        overdueCard_->setStyleSheet("");
    }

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

QString MainWindow::selectedKey(const QTableWidget* table) {
    const QModelIndexList rows = table->selectionModel()->selectedRows();
    if (rows.isEmpty()) {
        return QString();
    }
    return table->item(rows.first().row(), 0)->text();
}

QString MainWindow::selectedEquipmentId() const {
    return selectedKey(inventoryTable_);
}

QString MainWindow::selectedClientId() const {
    return selectedKey(clientsTable_);
}

std::size_t MainWindow::selectedContract() const {
    return selectedKey(contractsTable_).toUInt();
}

std::size_t MainWindow::selectedBooking() const {
    return selectedKey(bookingsTable_).toUInt();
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

void MainWindow::openRentDialog(RentMode mode) {
    if (service_->getClients().empty()) {
        QMessageBox::information(this, "Прокат", "Сначала добавьте хотя бы одного клиента.");
        return;
    }
    RentDialog dialog(*service_, mode, selectedEquipmentId(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        if (mode == RentMode::Rent) {
            const std::size_t number = service_->rentEquipment(dialog.getClientId(), dialog.getEquipmentId(),
                                                               dialog.getStartDate(), dialog.getDays());
            markChanged();
            statusBar()->showMessage(QString("Оформлен договор №%1").arg(number), 4000);
        } else {
            const std::size_t number = service_->bookEquipment(dialog.getClientId(), dialog.getEquipmentId(),
                                                               dialog.getStartDate(), dialog.getDays());
            markChanged();
            tabs_->setCurrentIndex(3);
            statusBar()->showMessage(QString("Создана бронь №%1").arg(number), 4000);
        }
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::rentEquipment() {
    openRentDialog(RentMode::Rent);
}

void MainWindow::returnEquipment() {
    std::size_t number = selectedContract();
    if (number == 0 || service_->findContract(number).isClosed()) {
        tabs_->setCurrentIndex(2);
        contractFilter_->setCurrentIndex(1);
        QMessageBox::information(this, "Возврат",
                                 "Выберите открытый договор в таблице и нажмите «Принять возврат».");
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
    openRentDialog(RentMode::Book);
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
        const QString message = QString("По брони №%1 оформлен договор №%2").arg(number).arg(contract);
        statusBar()->showMessage(message, 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::cancelBooking() {
    const std::size_t number = selectedBooking();
    if (number == 0) {
        return;
    }
    const QString question = QString("Отменить бронь №%1?").arg(number);
    if (QMessageBox::question(this, "Отмена брони", question) != QMessageBox::Yes) {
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

void MainWindow::addEquipment() {
    EquipmentDialog dialog(*service_, QString(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        std::unique_ptr<Equipment> equipment = EquipmentFactory::create(
            dialog.getType(), dialog.getId(), dialog.getName(), dialog.getPricePerDay(), dialog.getSize());
        service_->addEquipment(std::move(equipment));
        markChanged();
        statusBar()->showMessage("Добавлен инвентарь " + toQString(dialog.getId()), 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::editEquipment() {
    const QString id = selectedEquipmentId();
    if (id.isEmpty()) {
        QMessageBox::information(this, "Инвентарь", "Выберите инвентарь в таблице.");
        return;
    }
    EquipmentDialog dialog(*service_, id, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        service_->updateEquipment(id.toStdString(), dialog.getName(), dialog.getPricePerDay());
        markChanged();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::removeEquipment() {
    const QString id = selectedEquipmentId();
    if (id.isEmpty()) {
        QMessageBox::information(this, "Инвентарь", "Выберите инвентарь в таблице.");
        return;
    }
    if (QMessageBox::question(this, "Удаление", "Удалить инвентарь " + id + "?") != QMessageBox::Yes) {
        return;
    }
    try {
        service_->removeEquipment(id.toStdString());
        markChanged();
    } catch (const RentalError&) {
        QMessageBox::warning(this, "Удаление", "Нельзя удалить: по инвентарю есть договоры или брони.");
    }
}

void MainWindow::addClient() {
    ClientDialog dialog(*service_, QString(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        service_->addClient(Client(dialog.getId(), dialog.getFullName(), dialog.getPhone(),
                                   dialog.getPassport(), dialog.getLevel()));
        markChanged();
        statusBar()->showMessage("Добавлен клиент " + toQString(dialog.getFullName()), 4000);
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::editClient() {
    const QString id = selectedClientId();
    if (id.isEmpty()) {
        QMessageBox::information(this, "Клиенты", "Выберите клиента в таблице.");
        return;
    }
    ClientDialog dialog(*service_, id, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }
    try {
        service_->updateClient(id.toStdString(), dialog.getFullName(), dialog.getPhone(), dialog.getLevel());
        markChanged();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка", error.what());
    }
}

void MainWindow::removeClient() {
    const QString id = selectedClientId();
    if (id.isEmpty()) {
        QMessageBox::information(this, "Клиенты", "Выберите клиента в таблице.");
        return;
    }
    const QString name = toQString(service_->findClient(id.toStdString()).getFullName());
    if (QMessageBox::question(this, "Удаление", "Удалить клиента " + name + "?") != QMessageBox::Yes) {
        return;
    }
    try {
        service_->removeClient(id.toStdString());
        markChanged();
    } catch (const RentalError&) {
        QMessageBox::warning(this, "Удаление", "Нельзя удалить клиента, у которого есть договоры или брони.");
    }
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
