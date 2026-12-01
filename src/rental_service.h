#pragma once

#include "client.h"
#include "date.h"
#include "equipment.h"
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
    std::size_t nextContractNumber_;

    RentalContract& findContractForChange(std::size_t number);
    Equipment& findEquipmentForChange(const std::string& id);

public:
    static constexpr double LATE_FINE_RATE = 1.5;
    static constexpr int LONG_DELAY_DAYS = 10;
    static constexpr double LONG_DELAY_FINE = 1000.0;

    RentalService();

    void addEquipment(std::unique_ptr<Equipment> equipment);
    void addClient(const Client& client);

    const Equipment& findEquipment(const std::string& id) const;
    const Client& findClient(const std::string& id) const;
    const RentalContract& findContract(std::size_t number) const;

    std::size_t rentEquipment(const std::string& clientId, const std::string& equipmentId,
                              const Date& startDate, int days);
    double returnEquipment(std::size_t number, const Date& returnDate);

    std::vector<std::size_t> overdueContracts(const Date& today) const;
    std::vector<std::size_t> clientContracts(const std::string& clientId) const;
    double totalIncome() const;

    const std::vector<std::unique_ptr<Equipment>>& getInventory() const;
    const std::vector<Client>& getClients() const;
    const std::vector<RentalContract>& getContracts() const;
};
