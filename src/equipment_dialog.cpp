#include "equipment_dialog.h"
#include "equipment_factory.h"
#include "gui_helpers.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

EquipmentDialog::EquipmentDialog(const RentalService& service, const QString& equipmentId, QWidget* parent)
    : QDialog(parent), service_(service) {
    editMode_ = !equipmentId.isEmpty();
    setWindowTitle(editMode_ ? "Изменение инвентаря" : "Новый инвентарь");

    typeBox_ = new QComboBox(this);
    for (const std::string& type : EquipmentFactory::getTypes()) {
        typeBox_->addItem(typeTitle(type), toQString(type));
    }
    idLabel_ = new QLabel(this);
    nameEdit_ = new QLineEdit(this);
    nameEdit_->setPlaceholderText("Например, Fischer RC4");
    priceBox_ = new QDoubleSpinBox(this);
    priceBox_->setRange(0.0, 100000.0);
    priceBox_->setDecimals(2);
    priceBox_->setSuffix(" ₽");
    priceBox_->setValue(500.0);
    sizeBox_ = new QSpinBox(this);
    sizeBox_->setRange(1, 250);

    if (editMode_) {
        const Equipment& equipment = service_.findEquipment(equipmentId.toStdString());
        typeBox_->setCurrentIndex(typeBox_->findData(toQString(equipment.getType())));
        typeBox_->setEnabled(false);
        idLabel_->setText(equipmentId);
        nameEdit_->setText(toQString(equipment.getName()));
        priceBox_->setValue(equipment.getPricePerDay());
        sizeBox_->setValue(equipment.getSizeParameter());
        sizeBox_->setEnabled(false);
    }

    auto* form = new QFormLayout;
    form->addRow("Тип:", typeBox_);
    form->addRow("ID:", idLabel_);
    form->addRow("Название:", nameEdit_);
    form->addRow("Цена за сутки:", priceBox_);
    form->addRow("Размер:", sizeBox_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    okButton_ = buttons->button(QDialogButtonBox::Ok);
    okButton_->setText(editMode_ ? "Сохранить" : "Добавить");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(nameEdit_, &QLineEdit::textChanged, this, &EquipmentDialog::updateButton);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
    setMinimumWidth(380);
    adjustSize();

    connect(typeBox_, &QComboBox::currentIndexChanged, this, &EquipmentDialog::updateType);
    updateType();
    updateButton();
}

void EquipmentDialog::updateButton() {
    okButton_->setEnabled(!nameEdit_->text().trimmed().isEmpty());
}

void EquipmentDialog::updateType() {
    const std::string type = getType();
    if (type == "bicycle") {
        sizeBox_->setPrefix("рама ");
        sizeBox_->setSuffix("\"");
    } else if (type == "skates") {
        sizeBox_->setPrefix("размер ");
        sizeBox_->setSuffix("");
    } else {
        sizeBox_->setPrefix("");
        sizeBox_->setSuffix(" см");
    }
    if (editMode_) {
        return;
    }
    idLabel_->setText(toQString(service_.nextEquipmentId(type)));
    if (type == "bicycle") {
        sizeBox_->setValue(18);
    } else if (type == "skates") {
        sizeBox_->setValue(40);
    } else {
        sizeBox_->setValue(160);
    }
}

std::string EquipmentDialog::getType() const { return typeBox_->currentData().toString().toStdString(); }
std::string EquipmentDialog::getId() const { return idLabel_->text().toStdString(); }
std::string EquipmentDialog::getName() const { return nameEdit_->text().trimmed().toStdString(); }
double EquipmentDialog::getPricePerDay() const { return priceBox_->value(); }
int EquipmentDialog::getSize() const { return sizeBox_->value(); }
