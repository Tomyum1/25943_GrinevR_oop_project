#pragma once

/// @file rental_contract.h
/// @brief Rental contract.

#include "date.h"

#include <cstddef>
#include <ostream>
#include <string>

/// @brief Contract for one rented item.
/// Is open while the item is with the client and closed after the return.
class RentalContract {
private:
    std::size_t number_;
    std::string clientId_;
    std::string equipmentId_;
    Date startDate_;
    int days_;
    double price_;
    bool closed_;
    Date returnDate_;
    double fine_;

public:
    /// @brief Creates an open contract.
    /// @param number Contract number.
    /// @param clientId Client number.
    /// @param equipmentId Inventory number.
    /// @param startDate Day of issue.
    /// @param days Rental period in days.
    /// @param price Rental price.
    RentalContract(std::size_t number, const std::string& clientId, const std::string& equipmentId,
                   const Date& startDate, int days, double price);

    /// @return Contract number.
    std::size_t getNumber() const;
    /// @return Client number.
    const std::string& getClientId() const;
    /// @return Inventory number.
    const std::string& getEquipmentId() const;
    /// @return Day of issue.
    const Date& getStartDate() const;
    /// @return Day when the item must be returned.
    Date getEndDate() const;
    /// @return Rental period in days.
    int getDays() const;
    /// @return Rental price without fines.
    double getPrice() const;
    /// @return True if the item is returned.
    bool isClosed() const;
    /// @return Day of return for a closed contract.
    const Date& getReturnDate() const;
    /// @return Fine paid on return.
    double getFine() const;
    /// @return Price plus fine.
    double getTotal() const;

    /// @return True if the contract is open and the end date has passed.
    bool isOverdue(const Date& today) const;
    /// @return Number of overdue days, 0 if not overdue.
    int overdueDays(const Date& today) const;
    /// @brief Closes the contract on return.
    /// @param returnDate Day of return.
    /// @param fine Fine for the return.
    void close(const Date& returnDate, double fine);
};

/// @brief Prints a contract to a stream.
std::ostream& operator<<(std::ostream& output, const RentalContract& contract);
