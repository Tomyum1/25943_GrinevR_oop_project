#include "client_dialog.h"
#include "gui_helpers.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

static int countDigits(const QString& text) {
    int count = 0;
    for (QChar symbol : text) {
        if (symbol.isDigit()) {
            ++count;
        }
    }
    return count;
}

ClientDialog::ClientDialog(const RentalService& service, const QString& clientId, QWidget* parent)
    : QDialog(parent) {
    editMode_ = !clientId.isEmpty();
    setWindowTitle(editMode_ ? "Изменение клиента" : "Новый клиент");

    idLabel_ = new QLabel(this);
    nameEdit_ = new QLineEdit(this);
    nameEdit_->setPlaceholderText("Фамилия Имя Отчество");
    phoneEdit_ = new QLineEdit(this);
    phoneEdit_->setPlaceholderText("8 913 123-45-67");
    passportEdit_ = new QLineEdit(this);
    passportEdit_->setPlaceholderText("5012 345678");
    errorLabel_ = new QLabel(this);
    errorLabel_->setObjectName("errorLabel");

    levelBox_ = new QComboBox(this);
    levelBox_->addItem(levelTitle(ClientLevel::Regular), "regular");
    levelBox_->addItem(levelTitle(ClientLevel::Loyal), "loyal");
    levelBox_->addItem(levelTitle(ClientLevel::Vip), "vip");

    if (editMode_) {
        const Client& client = service.findClient(clientId.toStdString());
        idLabel_->setText(clientId);
        nameEdit_->setText(toQString(client.getFullName()));
        phoneEdit_->setText(toQString(client.getPhone()));
        passportEdit_->setText(toQString(client.getPassport()));
        passportEdit_->setEnabled(false);
        levelBox_->setCurrentIndex(levelBox_->findData(toQString(levelName(client.getLevel()))));
    } else {
        idLabel_->setText(toQString(service.nextClientId()));
    }

    auto* form = new QFormLayout;
    form->addRow("ID:", idLabel_);
    form->addRow("ФИО:", nameEdit_);
    form->addRow("Телефон:", phoneEdit_);
    form->addRow("Паспорт:", passportEdit_);
    form->addRow("Уровень:", levelBox_);
    form->addRow("", errorLabel_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    okButton_ = buttons->button(QDialogButtonBox::Ok);
    okButton_->setText(editMode_ ? "Сохранить" : "Добавить");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
    setMinimumWidth(400);
    adjustSize();

    connect(nameEdit_, &QLineEdit::textChanged, this, &ClientDialog::checkInput);
    connect(phoneEdit_, &QLineEdit::textChanged, this, &ClientDialog::checkInput);
    connect(passportEdit_, &QLineEdit::textChanged, this, &ClientDialog::checkInput);
    checkInput();
}

void ClientDialog::checkInput() {
    QString error;
    if (nameEdit_->text().trimmed().isEmpty()) {
        error = "Введите ФИО";
    } else if (countDigits(phoneEdit_->text()) != 11) {
        error = "Телефон: 11 цифр, начинается с 7 или 8";
    } else if (countDigits(passportEdit_->text()) != 10) {
        error = "Паспорт: 10 цифр";
    }
    errorLabel_->setText(error);
    okButton_->setEnabled(error.isEmpty());
}

std::string ClientDialog::getId() const { return idLabel_->text().toStdString(); }
std::string ClientDialog::getFullName() const { return nameEdit_->text().trimmed().toStdString(); }
std::string ClientDialog::getPhone() const { return phoneEdit_->text().toStdString(); }
std::string ClientDialog::getPassport() const { return passportEdit_->text().toStdString(); }

ClientLevel ClientDialog::getLevel() const {
    return levelFromName(levelBox_->currentData().toString().toStdString());
}
