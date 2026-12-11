#pragma once

/// @file booking.h
/// @brief Booking of equipment for future dates.

#include "date.h"

#include <cstddef>
#include <ostream>
#include <string>

/// @brief State of a booking.
enum class BookingStatus {
    Active,
    Issued,
    Cancelled
};

/// @brief Booking of one item for a period in the future.
/// An active booking can be issued as a contract or cancelled.
class Booking {
private:
    std::size_t number_;
    std::string clientId_;
    std::string equipmentId_;
    Date startDate_;
    int days_;
    BookingStatus status_;

public:
    /// @brief Creates a booking.
    /// @param number Booking number.
    /// @param clientId Client number.
    /// @param equipmentId Inventory number.
    /// @param startDate First day of the booking.
    /// @param days Length in days.
    /// @param status State of the booking.
    Booking(std::size_t number, const std::string& clientId, const std::string& equipmentId,
            const Date& startDate, int days, BookingStatus status = BookingStatus::Active);

    /// @brief Checks if two periods have common days.
    static bool intervalsOverlap(const Date& firstStart, int firstDays,
                                 const Date& secondStart, int secondDays);

    /// @return Booking number.
    std::size_t getNumber() const;
    /// @return Client number.
    const std::string& getClientId() const;
    /// @return Inventory number.
    const std::string& getEquipmentId() const;
    /// @return First day.
    const Date& getStartDate() const;
    /// @return Day after the last day.
    Date getEndDate() const;
    /// @return Length in days.
    int getDays() const;
    /// @return Current state.
    BookingStatus getStatus() const;
    /// @return True if the booking is still waiting for the client.
    bool isActive() const;

    /// @brief Checks if an active booking overlaps the given period.
    bool overlaps(const Date& startDate, int days) const;
    /// @brief Cancels the booking.
    void cancel();
    /// @brief Marks the booking as issued to the client.
    void markIssued();
};

/// @brief Converts a state to the name used in files.
std::string statusName(BookingStatus status);
/// @brief Prints a booking to a stream.
std::ostream& operator<<(std::ostream& output, const Booking& booking);
