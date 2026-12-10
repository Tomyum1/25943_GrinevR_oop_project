#pragma once

#include "rental_service.h"

#include <QDialog>
#include <QString>

#include <string>

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;

class ClientDialog : public QDialog {
    Q_OBJECT

private:
    bool editMode_ = false;

    QLabel* idLabel_ = nullptr;
    QLineEdit* nameEdit_ = nullptr;
    QLineEdit* phoneEdit_ = nullptr;
    QLineEdit* passportEdit_ = nullptr;
    QComboBox* levelBox_ = nullptr;
    QLabel* errorLabel_ = nullptr;
    QPushButton* okButton_ = nullptr;

private slots:
    void checkInput();

public:
    ClientDialog(const RentalService& service, const QString& clientId, QWidget* parent = nullptr);

    std::string getId() const;
    std::string getFullName() const;
    std::string getPhone() const;
    std::string getPassport() const;
    ClientLevel getLevel() const;
};
