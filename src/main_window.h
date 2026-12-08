#pragma once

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

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    std::unique_ptr<RentalService> service_;
    QString fileName_;

    QTabWidget* tabs_;
    QTableWidget* inventoryTable_;
    QTableWidget* clientsTable_;
    QTableWidget* contractsTable_;
    QTableWidget* bookingsTable_;

    QLineEdit* inventorySearch_;
    QComboBox* typeFilter_;
    QComboBox* availabilityFilter_;
    QLineEdit* contractSearch_;
    QComboBox* contractFilter_;

    QLabel* availableCard_;
    QLabel* openCard_;
    QLabel* overdueCard_;
    QLabel* statusLabel_;

    QAction* rentAction_;
    QAction* returnAction_;
    QAction* bookAction_;
    QAction* issueAction_;
    QAction* cancelAction_;

    static std::unique_ptr<RentalService> createService();
    static Date today();

    QWidget* createInventoryTab();
    QWidget* createClientsTab();
    QWidget* createContractsTab();
    QWidget* createBookingsTab();
    QWidget* createSummary();
    void createActions();
    void fillDemoData();

    void refreshInventory();
    void refreshClients();
    void refreshContracts();
    void refreshBookings();
    void refreshSummary();
    void refreshAll();
    void markChanged();
    bool askToSave();

    QString selectedEquipmentId() const;
    std::size_t selectedContract() const;
    std::size_t selectedBooking() const;

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void rentEquipment();
    void returnEquipment();
    void bookEquipment();
    void issueBooking();
    void cancelBooking();
    void showStatistics();
    void updateActions();
    void showBookingMenu(const QPoint& position);
    void openFile();
    bool saveFile();
    bool saveFileAs();

public:
    explicit MainWindow(QWidget* parent = nullptr);

    bool loadFile(const QString& fileName);
};
