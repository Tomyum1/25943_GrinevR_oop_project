#pragma once

/// @file rental_service.h
/// @brief Main logic of the rental shop.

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

/// @brief Main class of the rental logic.
/// Keeps inventory, clients, contracts and bookings, issues and returns items,
/// calculates prices and fines. The GUI works only through this class.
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
    /// @brief Creates an empty service with the base price calculator.
    RentalService();

    /// @brief Adds an item.
    /// @throws RentalError if the id already exists.
    void addEquipment(std::unique_ptr<Equipment> equipment);
    /// @brief Adds a client.
    /// @throws RentalError if the id or passport already exists.
    void addClient(const Client& client);
    /// @brief Adds a fine rule.
    void addFinePolicy(std::unique_ptr<FinePolicy> policy);
    /// @brief Sets the price calculator.
    void setPriceCalculator(std::unique_ptr<PriceCalculator> calculator);

    /// @brief Changes the name and price of an item.
    void updateEquipment(const std::string& id, const std::string& name, double pricePerDay);
    /// @brief Removes an item.
    /// @throws RentalError if the item has contracts or bookings.
    void removeEquipment(const std::string& id);
    /// @brief Changes the name, phone and level of a client.
    void updateClient(const std::string& id, const std::string& fullName, const std::string& phone,
                      ClientLevel level);
    /// @brief Removes a client.
    /// @throws RentalError if the client has contracts or bookings.
    void removeClient(const std::string& id);
    /// @return Free inventory number for a new item of the type.
    std::string nextEquipmentId(const std::string& type) const;
    /// @return Free number for a new client.
    std::string nextClientId() const;

    /// @brief Finds an item.
    /// @throws RentalError if not found.
    const Equipment& findEquipment(const std::string& id) const;
    /// @brief Finds a client.
    /// @throws RentalError if not found.
    const Client& findClient(const std::string& id) const;
    /// @brief Finds a contract.
    /// @throws RentalError if not found.
    const RentalContract& findContract(std::size_t number) const;
    /// @brief Finds a booking.
    /// @throws RentalError if not found.
    const Booking& findBooking(std::size_t number) const;

    /// @brief Calculates the price without creating a contract.
    double quotePrice(const std::string& clientId, const std::string& equipmentId,
                      const Date& startDate, int days) const;
    /// @return True if the item has no contracts or bookings in the period.
    bool isFree(const std::string& equipmentId, const Date& startDate, int days) const;

    /// @brief Issues an item to a client.
    /// @return Number of the new contract.
    /// @throws RentalError if the item is rented or booked.
    std::size_t rentEquipment(const std::string& clientId, const std::string& equipmentId,
                              const Date& startDate, int days);
    /// @brief Calculates the fine without closing the contract.
    double calculateFine(std::size_t number, const Date& returnDate, Damage damage = Damage::None) const;
    /// @brief Takes an item back and closes the contract.
    /// @return Fine for the return.
    double returnEquipment(std::size_t number, const Date& returnDate, Damage damage = Damage::None);
    /// @brief Adds a contract loaded from a file.
    void restoreContract(const RentalContract& contract);

    /// @brief Books an item for future dates.
    /// @return Number of the new booking.
    std::size_t bookEquipment(const std::string& clientId, const std::string& equipmentId,
                              const Date& startDate, int days);
    /// @brief Cancels an active booking.
    void cancelBooking(std::size_t number);
    /// @brief Issues a booked item.
    /// @return Number of the new contract.
    std::size_t issueBooking(std::size_t number);
    /// @brief Adds a booking loaded from a file.
    void restoreBooking(const Booking& booking);

    /// @return Numbers of overdue contracts on the given day.
    std::vector<std::size_t> overdueContracts(const Date& today) const;
    /// @return Numbers of all contracts of a client.
    std::vector<std::size_t> clientContracts(const std::string& clientId) const;
    /// @return Sum of prices and fines of all contracts.
    double totalIncome() const;
    /// @return True if the service has no data.
    bool isEmpty() const;

    /// @return All items.
    const std::vector<std::unique_ptr<Equipment>>& getInventory() const;
    /// @return All clients.
    const std::vector<Client>& getClients() const;
    /// @return All contracts.
    const std::vector<RentalContract>& getContracts() const;
    /// @return All bookings.
    const std::vector<Booking>& getBookings() const;
    /// @return All fine rules.
    const std::vector<std::unique_ptr<FinePolicy>>& getFinePolicies() const;
    /// @return Current price calculator.
    const PriceCalculator& getPriceCalculator() const;
};
