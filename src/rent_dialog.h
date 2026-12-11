#pragma once

/// @file rent_dialog.h
/// @brief Dialog for renting and booking.

#include "rental_service.h"

#include <QDialog>
#include <QString>

#include <string>

class QComboBox;
class QDateEdit;
class QLabel;
class QPushButton;
class QSpinBox;

/// @brief What the rent dialog is used for.
enum class RentMode {
    Rent,
    Book
};

/// @brief Dialog that collects client, item, date and period.
/// Shows the price and checks that the item is free on these dates.
class RentDialog : public QDialog {
    Q_OBJECT

private:
    const RentalService& service_;
    RentMode mode_;

    QComboBox* clientBox_ = nullptr;
    QComboBox* equipmentBox_ = nullptr;
    QDateEdit* startEdit_ = nullptr;
    QSpinBox* daysBox_ = nullptr;
    QLabel* endLabel_ = nullptr;
    QLabel* priceLabel_ = nullptr;
    QLabel* freeLabel_ = nullptr;
    QPushButton* okButton_ = nullptr;

private slots:
    void updatePreview();

public:
    /// @brief Creates the dialog.
    /// @param service Service with the data.
    /// @param mode Rent now or book for later.
    /// @param equipmentId Item that is selected at the start.
    /// @param parent Parent widget.
    RentDialog(const RentalService& service, RentMode mode, const QString& equipmentId,
               QWidget* parent = nullptr);

    /// @return Selected client number.
    std::string getClientId() const;
    /// @return Selected inventory number.
    std::string getEquipmentId() const;
    /// @return Selected start date.
    Date getStartDate() const;
    /// @return Selected period in days.
    int getDays() const;
};
