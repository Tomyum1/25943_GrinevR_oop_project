#pragma once

#include "date.h"

#include <cstddef>
#include <ostream>
#include <string>

enum class BookingStatus {
    Active,
    Issued,
    Cancelled
};

class Booking {
private:
    std::size_t number_;
    std::string clientId_;
    std::string equipmentId_;
    Date startDate_;
    int days_;
    BookingStatus status_;

public:
    Booking(std::size_t number, const std::string& clientId, const std::string& equipmentId,
            const Date& startDate, int days, BookingStatus status = BookingStatus::Active);

    static bool intervalsOverlap(const Date& firstStart, int firstDays,
                                 const Date& secondStart, int secondDays);

    std::size_t getNumber() const;
    const std::string& getClientId() const;
    const std::string& getEquipmentId() const;
    const Date& getStartDate() const;
    Date getEndDate() const;
    int getDays() const;
    BookingStatus getStatus() const;
    bool isActive() const;

    bool overlaps(const Date& startDate, int days) const;
    void cancel();
    void markIssued();
};

std::string statusName(BookingStatus status);
std::ostream& operator<<(std::ostream& output, const Booking& booking);
