#pragma once

#include "booking.h"
#include "client.h"
#include "date.h"
#include "equipment.h"
#include "fine_policy.h"
#include "price_calculator.h"
#include "rental_contract.h"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class RentalService {
private:
    std::vector<std::unique_ptr<Equipment>> inventory_;
    std::vector<Client> clients_;
    std::vector<RentalContract> contracts_;
    std::vector<Booking> bookings_;
    std::vector<std::unique_ptr<FinePolicy>> finePolicies_;
    std::unique_ptr<PriceCalculator> priceCalculator_;
    std::size_t nextContractNumber_;
    std::size_t nextBookingNumber_;

    RentalContract& findContractForChange(std::size_t number);
    Equipment& findEquipmentForChange(const std::string& id);
    Client& findClientForChange(const std::string& id);
    Booking& findBookingForChange(std::size_t number);
    bool isEquipmentUsed(const std::string& id) const;
    bool isClientUsed(const std::string& id) const;
    bool hasEquipment(const std::string& id) const;
    bool hasClient(const std::string& id) const;
    void checkPeriodIsFree(const std::string& equipmentId, const Date& startDate, int days,
                           std::size_t ignoredBooking) const;
    std::size_t createContract(const std::string& clientId, const std::string& equipmentId,
                               const Date& startDate, int days, std::size_t ignoredBooking);

public:
    RentalService();

    void addEquipment(std::unique_ptr<Equipment> equipment);
    void addClient(const Client& client);
    void addFinePolicy(std::unique_ptr<FinePolicy> policy);
    void setPriceCalculator(std::unique_ptr<PriceCalculator> calculator);

    void updateEquipment(const std::string& id, const std::string& name, double pricePerDay);
    void removeEquipment(const std::string& id);
    void updateClient(const std::string& id, const std::string& fullName, const std::string& phone,
                      ClientLevel level);
    void removeClient(const std::string& id);
    std::string nextEquipmentId(const std::string& type) const;
    std::string nextClientId() const;

    const Equipment& findEquipment(const std::string& id) const;
    const Client& findClient(const std::string& id) const;
    const RentalContract& findContract(std::size_t number) const;
    const Booking& findBooking(std::size_t number) const;

    double quotePrice(const std::string& clientId, const std::string& equipmentId,
                      const Date& startDate, int days) const;
    bool isFree(const std::string& equipmentId, const Date& startDate, int days) const;

    std::size_t rentEquipment(const std::string& clientId, const std::string& equipmentId,
                              const Date& startDate, int days);
    double calculateFine(std::size_t number, const Date& returnDate, Damage damage = Damage::None) const;
    double returnEquipment(std::size_t number, const Date& returnDate, Damage damage = Damage::None);
    void restoreContract(const RentalContract& contract);

    std::size_t bookEquipment(const std::string& clientId, const std::string& equipmentId,
                              const Date& startDate, int days);
    void cancelBooking(std::size_t number);
    std::size_t issueBooking(std::size_t number);
    void restoreBooking(const Booking& booking);

    std::vector<std::size_t> overdueContracts(const Date& today) const;
    std::vector<std::size_t> clientContracts(const std::string& clientId) const;
    double totalIncome() const;
    bool isEmpty() const;

    const std::vector<std::unique_ptr<Equipment>>& getInventory() const;
    const std::vector<Client>& getClients() const;
    const std::vector<RentalContract>& getContracts() const;
    const std::vector<Booking>& getBookings() const;
    const std::vector<std::unique_ptr<FinePolicy>>& getFinePolicies() const;
    const PriceCalculator& getPriceCalculator() const;
};
