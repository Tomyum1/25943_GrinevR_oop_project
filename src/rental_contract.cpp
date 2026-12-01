#include "rental_contract.h"

#include <iostream>
#include <stdexcept>

std::size_t RentalContract::nextNumber_ = 0;

RentalContract::RentalContract(Client* client, Equipment* equipment,
                               const Date& startDate, int days)
    : number_(0), client_(client), equipment_(equipment), startDate_(startDate),
      days_(days), price_(0.0), closed_(false) {
    if (client_ == nullptr || equipment_ == nullptr) {
        throw std::invalid_argument("Contract needs a client and equipment");
    }
    if (!equipment_->isAvailable()) {
        throw std::logic_error("Equipment is already rented");
    }
    price_ = equipment_->calculatePrice(days_);
    equipment_->setAvailable(false);
    number_ = ++nextNumber_;
}

std::size_t RentalContract::getNumber() const { return number_; }
const Client& RentalContract::getClient() const { return *client_; }
const Equipment& RentalContract::getEquipment() const { return *equipment_; }
const Date& RentalContract::getStartDate() const { return startDate_; }
Date RentalContract::getEndDate() const { return startDate_.addDays(days_); }
int RentalContract::getDays() const { return days_; }
double RentalContract::getPrice() const { return price_; }
bool RentalContract::isClosed() const { return closed_; }

bool RentalContract::isOverdue(const Date& today) const {
    return !closed_ && getEndDate() < today;
}

int RentalContract::overdueDays(const Date& today) const {
    return isOverdue(today) ? getEndDate().daysUntil(today) : 0;
}

void RentalContract::close() {
    if (closed_) {
        throw std::logic_error("Contract is already closed");
    }
    closed_ = true;
    equipment_->setAvailable(true);
}

void RentalContract::print() const {
    std::cout << "---------- CONTRACT #" << number_ << " ----------\n";
    std::cout << "Client: " << client_->getFullName() << " (" << client_->getPhone() << ")\n";
    std::cout << "Equipment: " << equipment_->getName() << " [" << equipment_->getId() << "]\n";
    std::cout << "From " << startDate_.toString() << " to " << getEndDate().toString()
              << " (" << days_ << " d.)\n";
    std::cout << "Price: " << price_ << '\n';
    std::cout << "Status: " << (closed_ ? "closed" : "open") << '\n';
    std::cout << "-----------------------------------\n";
}
