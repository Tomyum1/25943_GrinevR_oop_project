#include "booking.h"

#include <ostream>
#include <stdexcept>

Booking::Booking(std::size_t number, const std::string& clientId, const std::string& equipmentId,
                 const Date& startDate, int days, BookingStatus status)
    : number_(number), clientId_(clientId), equipmentId_(equipmentId), startDate_(startDate),
      days_(days), status_(status) {
    if (days_ <= 0) {
        throw std::invalid_argument("Booking period must be positive");
    }
}

bool Booking::intervalsOverlap(const Date& firstStart, int firstDays,
                               const Date& secondStart, int secondDays) {
    return firstStart < secondStart.addDays(secondDays) && secondStart < firstStart.addDays(firstDays);
}

std::size_t Booking::getNumber() const { return number_; }
const std::string& Booking::getClientId() const { return clientId_; }
const std::string& Booking::getEquipmentId() const { return equipmentId_; }
const Date& Booking::getStartDate() const { return startDate_; }
Date Booking::getEndDate() const { return startDate_.addDays(days_); }
int Booking::getDays() const { return days_; }
BookingStatus Booking::getStatus() const { return status_; }
bool Booking::isActive() const { return status_ == BookingStatus::Active; }

bool Booking::overlaps(const Date& startDate, int days) const {
    return isActive() && intervalsOverlap(startDate_, days_, startDate, days);
}

void Booking::cancel() {
    if (!isActive()) {
        throw std::logic_error("Only active booking can be cancelled");
    }
    status_ = BookingStatus::Cancelled;
}

void Booking::markIssued() {
    if (!isActive()) {
        throw std::logic_error("Only active booking can be issued");
    }
    status_ = BookingStatus::Issued;
}

std::string statusName(BookingStatus status) {
    switch (status) {
    case BookingStatus::Issued:
        return "issued";
    case BookingStatus::Cancelled:
        return "cancelled";
    case BookingStatus::Active:
        break;
    }
    return "active";
}

std::ostream& operator<<(std::ostream& output, const Booking& booking) {
    return output << "Booking #" << booking.getNumber() << ": " << booking.getClientId() << ", "
                  << booking.getEquipmentId() << ", " << booking.getStartDate() << " - "
                  << booking.getEndDate() << " (" << statusName(booking.getStatus()) << ")";
}
