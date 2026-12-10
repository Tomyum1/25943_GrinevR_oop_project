#pragma once

#include "rental_service.h"

#include <QDialog>
#include <QString>

#include <string>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;

class EquipmentDialog : public QDialog {
    Q_OBJECT

private:
    const RentalService& service_;
    bool editMode_ = false;

    QComboBox* typeBox_ = nullptr;
    QLabel* idLabel_ = nullptr;
    QLineEdit* nameEdit_ = nullptr;
    QDoubleSpinBox* priceBox_ = nullptr;
    QSpinBox* sizeBox_ = nullptr;
    QPushButton* okButton_ = nullptr;

private slots:
    void updateType();
    void updateButton();

public:
    EquipmentDialog(const RentalService& service, const QString& equipmentId, QWidget* parent = nullptr);

    std::string getType() const;
    std::string getId() const;
    std::string getName() const;
    double getPricePerDay() const;
    int getSize() const;
};
