#pragma once

#include "date.h"

#include <cstddef>
#include <ostream>
#include <string>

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
    RentalContract(std::size_t number, const std::string& clientId, const std::string& equipmentId,
                   const Date& startDate, int days, double price);

    std::size_t getNumber() const;
    const std::string& getClientId() const;
    const std::string& getEquipmentId() const;
    const Date& getStartDate() const;
    Date getEndDate() const;
    int getDays() const;
    double getPrice() const;
    bool isClosed() const;
    const Date& getReturnDate() const;
    double getFine() const;
    double getTotal() const;

    bool isOverdue(const Date& today) const;
    int overdueDays(const Date& today) const;
    void close(const Date& returnDate, double fine);
};

std::ostream& operator<<(std::ostream& output, const RentalContract& contract);
