#include "return_dialog.h"
#include "gui_helpers.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

ReturnDialog::ReturnDialog(const RentalService& service, std::size_t number, QWidget* parent)
    : QDialog(parent), service_(service), number_(number) {
    const RentalContract& contract = service_.findContract(number_);
    const Client& client = service_.findClient(contract.getClientId());
    const Equipment& equipment = service_.findEquipment(contract.getEquipmentId());

    setWindowTitle(QString("Возврат по договору №%1").arg(number_));

    returnEdit_ = new QDateEdit(QDate::currentDate(), this);
    returnEdit_->setCalendarPopup(true);
    returnEdit_->setDisplayFormat("dd.MM.yyyy");
    returnEdit_->setMinimumDate(toQDate(contract.getStartDate()));

    damageBox_ = new QComboBox(this);
    damageBox_->addItem("Без повреждений", static_cast<int>(Damage::None));
    damageBox_->addItem("Незначительные повреждения", static_cast<int>(Damage::Minor));
    damageBox_->addItem("Серьёзные повреждения", static_cast<int>(Damage::Major));
    delayLabel_ = new QLabel(this);
    fineLabel_ = new QLabel(this);
    fineLabel_->setObjectName("fineLabel");
    totalLabel_ = new QLabel(this);
    totalLabel_->setObjectName("priceLabel");

    auto* form = new QFormLayout;
    form->addRow("Клиент:", new QLabel(toQString(client.getFullName()), this));
    form->addRow("Инвентарь:", new QLabel(toQString(equipment.getName()), this));
    const std::string period = contract.getStartDate().toString() + " - " + contract.getEndDate().toString();
    form->addRow("Период:", new QLabel(toQString(period), this));
    form->addRow("Стоимость проката:", new QLabel(money(contract.getPrice()), this));
    form->addRow("Дата возврата:", returnEdit_);
    form->addRow("Состояние:", damageBox_);
    form->addRow("Просрочка:", delayLabel_);
    form->addRow("Штраф:", fineLabel_);
    form->addRow("Итого:", totalLabel_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText("Принять возврат");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
    setMinimumWidth(520);
    adjustSize();

    connect(returnEdit_, &QDateEdit::dateChanged, this, &ReturnDialog::updatePreview);
    connect(damageBox_, &QComboBox::currentIndexChanged, this, &ReturnDialog::updatePreview);
    updatePreview();
}

void ReturnDialog::updatePreview() {
    const RentalContract& contract = service_.findContract(number_);
    const int delay = contract.overdueDays(getReturnDate());
    delayLabel_->setText(delay > 0 ? QString("%1 дн.").arg(delay) : "нет");
    const double fine = service_.calculateFine(number_, getReturnDate(), getDamage());
    fineLabel_->setText(money(fine));
    totalLabel_->setText(money(contract.getPrice() + fine));
}

Date ReturnDialog::getReturnDate() const { return fromQDate(returnEdit_->date()); }

Damage ReturnDialog::getDamage() const {
    return static_cast<Damage>(damageBox_->currentData().toInt());
}
