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

    QDateEdit* returnEdit_;
    QComboBox* damageBox_;
    QLabel* delayLabel_;
    QLabel* fineLabel_;
    QLabel* totalLabel_;

private slots:
    void updatePreview();

public:
    ReturnDialog(const RentalService& service, std::size_t number, QWidget* parent = nullptr);

    Date getReturnDate() const;
    Damage getDamage() const;
};
