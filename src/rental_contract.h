#pragma once

#include "client.h"
#include "date.h"
#include "equipment.h"

#include <cstddef>

class RentalContract {
private:
    static std::size_t nextNumber_;

    std::size_t number_;
    Client* client_;
    Equipment* equipment_;
    Date startDate_;
    int days_;
    double price_;
    bool closed_;

public:
    RentalContract(Client* client, Equipment* equipment, const Date& startDate, int days);

    std::size_t getNumber() const;
    const Client& getClient() const;
    const Equipment& getEquipment() const;
    const Date& getStartDate() const;
    Date getEndDate() const;
    int getDays() const;
    double getPrice() const;
    bool isClosed() const;

    bool isOverdue(const Date& today) const;
    int overdueDays(const Date& today) const;
    void close();

    void print() const;
};
