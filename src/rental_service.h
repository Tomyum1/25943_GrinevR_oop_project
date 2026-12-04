#pragma once

#include "client.h"
#include "date.h"
#include "equipment.h"
#include "fine_policy.h"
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
    std::vector<std::unique_ptr<FinePolicy>> finePolicies_;
    std::size_t nextContractNumber_;

    RentalContract& findContractForChange(std::size_t number);
    Equipment& findEquipmentForChange(const std::string& id);

public:
    RentalService();

    void addEquipment(std::unique_ptr<Equipment> equipment);
    void addClient(const Client& client);
    void addFinePolicy(std::unique_ptr<FinePolicy> policy);

    const Equipment& findEquipment(const std::string& id) const;
    const Client& findClient(const std::string& id) const;
    const RentalContract& findContract(std::size_t number) const;

    std::size_t rentEquipment(const std::string& clientId, const std::string& equipmentId,
                              const Date& startDate, int days);
    double calculateFine(std::size_t number, const Date& returnDate, Damage damage = Damage::None) const;
    double returnEquipment(std::size_t number, const Date& returnDate, Damage damage = Damage::None);
    void restoreContract(const RentalContract& contract);

    std::vector<std::size_t> overdueContracts(const Date& today) const;
    std::vector<std::size_t> clientContracts(const std::string& clientId) const;
    double totalIncome() const;
    bool isEmpty() const;

    const std::vector<std::unique_ptr<Equipment>>& getInventory() const;
    const std::vector<Client>& getClients() const;
    const std::vector<RentalContract>& getContracts() const;
    const std::vector<std::unique_ptr<FinePolicy>>& getFinePolicies() const;
};
