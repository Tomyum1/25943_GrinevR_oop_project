#pragma once

#include "rental_service.h"

#include <QDialog>
#include <QString>

#include <string>

class QComboBox;
class QDateEdit;
class QLabel;
class QPushButton;
class QSpinBox;

enum class RentMode {
    Rent,
    Book
};

class RentDialog : public QDialog {
    Q_OBJECT

private:
    const RentalService& service_;
    RentMode mode_;

    QComboBox* clientBox_;
    QComboBox* equipmentBox_;
    QDateEdit* startEdit_;
    QSpinBox* daysBox_;
    QLabel* endLabel_;
    QLabel* priceLabel_;
    QLabel* freeLabel_;
    QPushButton* okButton_;

private slots:
    void updatePreview();

public:
    RentDialog(const RentalService& service, RentMode mode, const QString& equipmentId,
               QWidget* parent = nullptr);

    std::string getClientId() const;
    std::string getEquipmentId() const;
    Date getStartDate() const;
    int getDays() const;
};
