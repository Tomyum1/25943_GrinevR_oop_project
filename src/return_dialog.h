#pragma once

#include "fine_policy.h"
#include "rental_service.h"

#include <QDialog>

#include <cstddef>

class QComboBox;
class QDateEdit;
class QLabel;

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
    ReturnDialog(const RentalService& service, std::size_t number, QWidget* parent = nullptr);

    Date getReturnDate() const;
    Damage getDamage() const;
};
