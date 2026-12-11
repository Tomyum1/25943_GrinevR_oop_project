#pragma once

/// @file return_dialog.h
/// @brief Dialog for returning an item.

#include "fine_policy.h"
#include "rental_service.h"

#include <QDialog>

#include <cstddef>

class QComboBox;
class QDateEdit;
class QLabel;

/// @brief Dialog that asks the return date and condition and shows the fine.
class ReturnDialog : public QDialog {
    Q_OBJECT

private:
    const RentalService& service_;
    std::size_t number_;

    QDateEdit* returnEdit_ = nullptr;
    QComboBox* damageBox_ = nullptr;
    QLabel* delayLabel_ = nullptr;
    QLabel* fineLabel_ = nullptr;
    QLabel* totalLabel_ = nullptr;

private slots:
    void updatePreview();

public:
    /// @brief Creates the dialog for an open contract.
    /// @param service Service with the contract.
    /// @param number Contract number.
    /// @param parent Parent widget.
    ReturnDialog(const RentalService& service, std::size_t number, QWidget* parent = nullptr);

    /// @return Selected return date.
    Date getReturnDate() const;
    /// @return Selected condition of the item.
    Damage getDamage() const;
};
