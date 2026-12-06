#pragma once

#include "rental_service.h"

#include <QMainWindow>
#include <QString>

#include <memory>

class QLabel;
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
    QLabel* statusLabel_;

    static std::unique_ptr<RentalService> createService();
    static Date today();

    void createMenu();
    void fillDemoData();
    void refreshInventory();
    void refreshClients();
    void refreshContracts();
    void refreshBookings();
    void refreshStatus();
    void refreshAll();

private slots:
    void openFile();
    void saveFile();
    void saveFileAs();
    void showStatistics();

public:
    explicit MainWindow(QWidget* parent = nullptr);

    bool loadFile(const QString& fileName);
};
