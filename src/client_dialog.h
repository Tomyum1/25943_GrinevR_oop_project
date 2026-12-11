#pragma once

/// @file client_dialog.h
/// @brief Dialog for adding and editing a client.

#include "rental_service.h"

#include <QDialog>
#include <QString>

#include <string>

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;

/// @brief Dialog for a new client or for changing an existing one.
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
    /// @brief Creates the dialog.
    /// @param service Service with the data.
    /// @param clientId Client to change, empty for a new client.
    /// @param parent Parent widget.
    ClientDialog(const RentalService& service, const QString& clientId, QWidget* parent = nullptr);

    /// @return Client number.
    std::string getId() const;
    /// @return Entered full name.
    std::string getFullName() const;
    /// @return Entered phone.
    std::string getPhone() const;
    /// @return Entered passport.
    std::string getPassport() const;
    /// @return Selected level.
    ClientLevel getLevel() const;
};
