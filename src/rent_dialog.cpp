#include "rent_dialog.h"
#include "gui_helpers.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

RentDialog::RentDialog(const RentalService& service, RentMode mode, const QString& equipmentId,
                       QWidget* parent)
    : QDialog(parent), service_(service), mode_(mode), clientBox_(new QComboBox(this)),
      equipmentBox_(new QComboBox(this)), startEdit_(new QDateEdit(QDate::currentDate(), this)),
      daysBox_(new QSpinBox(this)), endLabel_(new QLabel(this)), priceLabel_(new QLabel(this)),
      freeLabel_(new QLabel(this)), okButton_(nullptr) {
    setWindowTitle(mode_ == RentMode::Rent ? "Оформление выдачи" : "Бронирование");
    setMinimumWidth(420);

    for (const Client& client : service_.getClients()) {
        clientBox_->addItem(toQString(client.getFullName()) + "  (" + levelTitle(client.getLevel()) + ")",
                            toQString(client.getId()));
    }
    for (const auto& item : service_.getInventory()) {
        if (mode_ == RentMode::Book || item->isAvailable()) {
            equipmentBox_->addItem(typeTitle(item->getType()) + ": " + toQString(item->getName()) +
                                       "  [" + toQString(item->getId()) + "]",
                                   toQString(item->getId()));
        }
    }
    const int selected = equipmentBox_->findData(equipmentId);
    if (selected >= 0) {
        equipmentBox_->setCurrentIndex(selected);
    }

    startEdit_->setCalendarPopup(true);
    startEdit_->setDisplayFormat("dd.MM.yyyy");
    daysBox_->setRange(1, 90);
    daysBox_->setValue(1);
    daysBox_->setSuffix(" дн.");
    priceLabel_->setObjectName("priceLabel");
    freeLabel_->setWordWrap(true);
    if (mode_ == RentMode::Book) {
        startEdit_->setDate(QDate::currentDate().addDays(1));
        startEdit_->setMinimumDate(QDate::currentDate());
    }

    auto* form = new QFormLayout;
    form->addRow("Клиент:", clientBox_);
    form->addRow("Инвентарь:", equipmentBox_);
    form->addRow(mode_ == RentMode::Rent ? "Дата выдачи:" : "Начало брони:", startEdit_);
    form->addRow("Срок:", daysBox_);
    form->addRow("Вернуть до:", endLabel_);
    form->addRow("Стоимость:", priceLabel_);
    form->addRow("", freeLabel_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    okButton_ = buttons->button(QDialogButtonBox::Ok);
    okButton_->setText(mode_ == RentMode::Rent ? "Оформить" : "Забронировать");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    connect(clientBox_, &QComboBox::currentIndexChanged, this, &RentDialog::updatePreview);
    connect(equipmentBox_, &QComboBox::currentIndexChanged, this, &RentDialog::updatePreview);
    connect(startEdit_, &QDateEdit::dateChanged, this, &RentDialog::updatePreview);
    connect(daysBox_, &QSpinBox::valueChanged, this, &RentDialog::updatePreview);
    updatePreview();
}

void RentDialog::updatePreview() {
    endLabel_->setText(startEdit_->date().addDays(daysBox_->value()).toString("dd.MM.yyyy"));
    if (clientBox_->count() == 0 || equipmentBox_->count() == 0) {
        okButton_->setEnabled(false);
        priceLabel_->setText("—");
        freeLabel_->setText("Нет подходящего инвентаря или клиентов.");
        return;
    }
    const Equipment& equipment = service_.findEquipment(getEquipmentId());
    const double base = equipment.calculatePrice(getDays());
    const double price = service_.quotePrice(getClientId(), getEquipmentId(), getStartDate(), getDays());
    QString text = money(price);
    if (price < base - 0.005) {
        text += QString("  (без скидок %1)").arg(money(base));
    } else if (price > base + 0.005) {
        text += "  (высокий сезон)";
    }
    priceLabel_->setText(text);

    const bool free = service_.isFree(getEquipmentId(), getStartDate(), getDays());
    okButton_->setEnabled(free);
    freeLabel_->setText(free ? "" : "<span style='color:#b91c1c;'>На эти даты инвентарь уже занят "
                                    "или забронирован.</span>");
}

std::string RentDialog::getClientId() const {
    return clientBox_->currentData().toString().toStdString();
}

std::string RentDialog::getEquipmentId() const {
    return equipmentBox_->currentData().toString().toStdString();
}

Date RentDialog::getStartDate() const { return fromQDate(startEdit_->date()); }
int RentDialog::getDays() const { return daysBox_->value(); }
