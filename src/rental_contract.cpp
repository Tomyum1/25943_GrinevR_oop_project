#include "rental_contract.h"

#include <ostream>
#include <stdexcept>

RentalContract::RentalContract(std::size_t number, const std::string& clientId,
                               const std::string& equipmentId, const Date& startDate,
                               int days, double price)
    : number_(number), clientId_(clientId), equipmentId_(equipmentId), startDate_(startDate),
      days_(days), price_(price), closed_(false), returnDate_(), fine_(0.0) {
    if (days_ <= 0) {
        throw std::invalid_argument("Rental period must be positive");
    }
}

std::size_t RentalContract::getNumber() const { return number_; }
const std::string& RentalContract::getClientId() const { return clientId_; }
const std::string& RentalContract::getEquipmentId() const { return equipmentId_; }
const Date& RentalContract::getStartDate() const { return startDate_; }
Date RentalContract::getEndDate() const { return startDate_.addDays(days_); }
int RentalContract::getDays() const { return days_; }
double RentalContract::getPrice() const { return price_; }
bool RentalContract::isClosed() const { return closed_; }
const Date& RentalContract::getReturnDate() const { return returnDate_; }
double RentalContract::getFine() const { return fine_; }
double RentalContract::getTotal() const { return price_ + fine_; }

bool RentalContract::isOverdue(const Date& today) const {
    return !closed_ && getEndDate() < today;
}

int RentalContract::overdueDays(const Date& today) const {
    return isOverdue(today) ? getEndDate().daysUntil(today) : 0;
}

void RentalContract::close(const Date& returnDate, double fine) {
    if (closed_) {
        throw std::logic_error("Contract is already closed");
    }
    if (returnDate < startDate_) {
        throw std::invalid_argument("Return date is before start date");
    }
    returnDate_ = returnDate;
    fine_ = fine;
    closed_ = true;
}

std::ostream& operator<<(std::ostream& output, const RentalContract& contract) {
    output << "---------- CONTRACT #" << contract.getNumber() << " ----------\n";
    output << "Client: " << contract.getClientId() << "\nEquipment: " << contract.getEquipmentId() << '\n';
    output << "From " << contract.getStartDate() << " to " << contract.getEndDate()
           << " (" << contract.getDays() << " d.)\n";
    output << "Price: " << contract.getPrice() << '\n';
    if (contract.isClosed()) {
        output << "Returned: " << contract.getReturnDate() << "\nFine: " << contract.getFine() << '\n';
    }
    output << "Status: " << (contract.isClosed() ? "closed" : "open") << '\n';
    output << "-----------------------------------\n";
    return output;
}
