#pragma once

/// @file equipment_dialog.h
/// @brief Dialog for adding and editing equipment.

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

/// @brief Dialog for a new item or for changing an existing one.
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
    /// @brief Creates the dialog.
    /// @param service Service with the data.
    /// @param equipmentId Item to change, empty for a new item.
    /// @param parent Parent widget.
    EquipmentDialog(const RentalService& service, const QString& equipmentId, QWidget* parent = nullptr);

    /// @return Selected type.
    std::string getType() const;
    /// @return Inventory number.
    std::string getId() const;
    /// @return Entered name.
    std::string getName() const;
    /// @return Entered price for one day.
    double getPricePerDay() const;
    /// @return Entered size.
    int getSize() const;
};
