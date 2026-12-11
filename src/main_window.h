#pragma once

/// @file main_window.h
/// @brief Main window of the application.

#include "rent_dialog.h"
#include "rental_service.h"

#include <QMainWindow>
#include <QString>

#include <cstddef>
#include <memory>

class QAction;
class QComboBox;
class QLabel;
class QLineEdit;
class QPoint;
class QTableWidget;
class QTabWidget;

/// @brief Main window: toolbar, summary cards and tabs with tables.
/// The window shows the data of RentalService and calls its methods.
/// After every change the data is saved to the local data file.
class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    std::unique_ptr<RentalService> service_;
    QString fileName_;

    QTabWidget* tabs_ = nullptr;
    QTableWidget* inventoryTable_ = nullptr;
    QTableWidget* clientsTable_ = nullptr;
    QTableWidget* contractsTable_ = nullptr;
    QTableWidget* bookingsTable_ = nullptr;

    QLineEdit* inventorySearch_ = nullptr;
    QComboBox* typeFilter_ = nullptr;
    QComboBox* availabilityFilter_ = nullptr;
    QLineEdit* contractSearch_ = nullptr;
    QComboBox* contractFilter_ = nullptr;

    QLabel* availableCard_ = nullptr;
    QLabel* openCard_ = nullptr;
    QLabel* overdueCard_ = nullptr;
    QLabel* statusLabel_ = nullptr;

    QAction* rentAction_ = nullptr;
    QAction* returnAction_ = nullptr;
    QAction* bookAction_ = nullptr;
    QAction* issueAction_ = nullptr;
    QAction* cancelAction_ = nullptr;

    static std::unique_ptr<RentalService> createService();
    static Date today();

    QWidget* createInventoryTab();
    QWidget* createClientsTab();
    QWidget* createContractsTab();
    QWidget* createBookingsTab();
    QWidget* createSummary();
    void createActions();

    void refreshInventory();
    void refreshClients();
    void refreshContracts();
    void refreshBookings();
    void refreshSummary();
    void refreshAll();
    void markChanged();
    void saveData();
    bool confirmReplace();
    static QString dataFileName();
    static QString demoFileName();

    static void setupTable(QTableWidget* table, const QStringList& headers);
    static QString selectedKey(const QTableWidget* table);
    QString selectedEquipmentId() const;
    QString selectedClientId() const;
    std::size_t selectedContract() const;
    std::size_t selectedBooking() const;
    void openRentDialog(RentMode mode);

private slots:
    void rentEquipment();
    void returnEquipment();
    void bookEquipment();
    void issueBooking();
    void cancelBooking();
    void showStatistics();
    void addEquipment();
    void editEquipment();
    void removeEquipment();
    void addClient();
    void editClient();
    void removeClient();
    void updateActions();
    void showBookingMenu(const QPoint& position);
    void openFile();
    void exportFile();
    void loadDemo();

public:
    /// @brief Creates the window and loads the saved data.
    /// If there is no saved data yet, the demo data is loaded.
    explicit MainWindow(QWidget* parent = nullptr);

    /// @brief Loads data from a file instead of the current data.
    /// @return False if the file cannot be read.
    bool loadFile(const QString& fileName);
};
