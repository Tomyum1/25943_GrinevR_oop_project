#include "rental_service.h"
#include "rental_error.h"

#include <utility>

RentalService::RentalService() : nextContractNumber_(0) {
}

void RentalService::addEquipment(std::unique_ptr<Equipment> equipment) {
    if (equipment == nullptr) {
        throw RentalError("Equipment is empty");
    }
    for (const auto& item : inventory_) {
        if (item->getId() == equipment->getId()) {
            throw RentalError("Equipment " + equipment->getId() + " already exists");
        }
    }
    inventory_.push_back(std::move(equipment));
}

void RentalService::addClient(const Client& client) {
    for (const Client& item : clients_) {
        if (item.getId() == client.getId()) {
            throw RentalError("Client " + client.getId() + " already exists");
        }
        if (item.getPassport() == client.getPassport()) {
            throw RentalError("Client with passport " + client.getPassport() + " already exists");
        }
    }
    clients_.push_back(client);
}

void RentalService::addFinePolicy(std::unique_ptr<FinePolicy> policy) {
    if (policy == nullptr) {
        throw RentalError("Fine policy is empty");
    }
    finePolicies_.push_back(std::move(policy));
}

Equipment& RentalService::findEquipmentForChange(const std::string& id) {
    for (auto& item : inventory_) {
        if (item->getId() == id) {
            return *item;
        }
    }
    throw RentalError("Equipment " + id + " not found");
}

const Equipment& RentalService::findEquipment(const std::string& id) const {
    for (const auto& item : inventory_) {
        if (item->getId() == id) {
            return *item;
        }
    }
    throw RentalError("Equipment " + id + " not found");
}

const Client& RentalService::findClient(const std::string& id) const {
    for (const Client& client : clients_) {
        if (client.getId() == id) {
            return client;
        }
    }
    throw RentalError("Client " + id + " not found");
}

RentalContract& RentalService::findContractForChange(std::size_t number) {
    for (RentalContract& contract : contracts_) {
        if (contract.getNumber() == number) {
            return contract;
        }
    }
    throw RentalError("Contract #" + std::to_string(number) + " not found");
}

const RentalContract& RentalService::findContract(std::size_t number) const {
    for (const RentalContract& contract : contracts_) {
        if (contract.getNumber() == number) {
            return contract;
        }
    }
    throw RentalError("Contract #" + std::to_string(number) + " not found");
}

std::size_t RentalService::rentEquipment(const std::string& clientId, const std::string& equipmentId,
                                         const Date& startDate, int days) {
    findClient(clientId);
    Equipment& equipment = findEquipmentForChange(equipmentId);
    if (!equipment.isAvailable()) {
        throw RentalError("Equipment " + equipmentId + " is already rented");
    }

    const double price = equipment.calculatePrice(days);
    contracts_.emplace_back(nextContractNumber_ + 1, clientId, equipmentId, startDate, days, price);
    ++nextContractNumber_;
    equipment.setAvailable(false);
    return nextContractNumber_;
}

double RentalService::calculateFine(std::size_t number, const Date& returnDate, Damage damage) const {
    const RentalContract& contract = findContract(number);
    const Equipment& equipment = findEquipment(contract.getEquipmentId());

    double fine = 0.0;
    for (const auto& policy : finePolicies_) {
        fine += policy->calculate(contract, equipment, returnDate, damage);
    }
    return fine;
}

double RentalService::returnEquipment(std::size_t number, const Date& returnDate, Damage damage) {
    RentalContract& contract = findContractForChange(number);
    if (contract.isClosed()) {
        throw RentalError("Contract #" + std::to_string(number) + " is already closed");
    }
    Equipment& equipment = findEquipmentForChange(contract.getEquipmentId());

    const double fine = calculateFine(number, returnDate, damage);
    contract.close(returnDate, fine);
    equipment.setAvailable(true);
    return fine;
}

void RentalService::restoreContract(const RentalContract& contract) {
    findClient(contract.getClientId());
    Equipment& equipment = findEquipmentForChange(contract.getEquipmentId());
    for (const RentalContract& item : contracts_) {
        if (item.getNumber() == contract.getNumber()) {
            throw RentalError("Contract #" + std::to_string(contract.getNumber()) + " already exists");
        }
    }
    if (!contract.isClosed()) {
        if (!equipment.isAvailable()) {
            throw RentalError("Equipment " + equipment.getId() + " is in two open contracts");
        }
        equipment.setAvailable(false);
    }
    contracts_.push_back(contract);
    if (contract.getNumber() > nextContractNumber_) {
        nextContractNumber_ = contract.getNumber();
    }
}

std::vector<std::size_t> RentalService::overdueContracts(const Date& today) const {
    std::vector<std::size_t> numbers;
    for (const RentalContract& contract : contracts_) {
        if (contract.isOverdue(today)) {
            numbers.push_back(contract.getNumber());
        }
    }
    return numbers;
}

std::vector<std::size_t> RentalService::clientContracts(const std::string& clientId) const {
    std::vector<std::size_t> numbers;
    for (const RentalContract& contract : contracts_) {
        if (contract.getClientId() == clientId) {
            numbers.push_back(contract.getNumber());
        }
    }
    return numbers;
}

double RentalService::totalIncome() const {
    double income = 0.0;
    for (const RentalContract& contract : contracts_) {
        income += contract.getTotal();
    }
    return income;
}

bool RentalService::isEmpty() const {
    return inventory_.empty() && clients_.empty() && contracts_.empty();
}

const std::vector<std::unique_ptr<Equipment>>& RentalService::getInventory() const { return inventory_; }
const std::vector<Client>& RentalService::getClients() const { return clients_; }
const std::vector<RentalContract>& RentalService::getContracts() const { return contracts_; }
const std::vector<std::unique_ptr<FinePolicy>>& RentalService::getFinePolicies() const {
    return finePolicies_;
}
