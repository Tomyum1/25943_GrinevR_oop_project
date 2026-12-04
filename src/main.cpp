#include "bicycle.h"
#include "fine_policy.h"
#include "rental_error.h"
#include "rental_service.h"
#include "repository.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <iostream>
#include <memory>
#include <stdexcept>

static void printContracts(const RentalService& service) {
    for (const RentalContract& contract : service.getContracts()) {
        std::cout << contract;
    }
}

int main() {
    RentalService service;
    service.addEquipment(std::make_unique<Bicycle>("BIKE-001", "Stels Navigator 500", 600.0, 20));
    service.addEquipment(std::make_unique<Skis>("SKI-001", "Fischer RC4", 800.0, 170));
    service.addEquipment(std::make_unique<Snowboard>("SNOW-001", "Burton Ripcord", 900.0, 155));
    service.addEquipment(std::make_unique<Skates>("SKATE-001", "Bauer X-LP", 300.0, 42));

    service.addClient(Client("CL-001", "Ivanov Ivan", "8 (913) 123-45-67", "5012 345678"));
    service.addClient(Client("CL-002", "Petrova Maria", "+7 923 765 43 21", "5015 112233"));

    service.addFinePolicy(std::make_unique<LateFinePolicy>());
    service.addFinePolicy(std::make_unique<DamageFinePolicy>());

    std::cout << "========== CLIENTS ==========\n";
    for (const Client& client : service.getClients()) {
        std::cout << client;
    }

    std::cout << "\n========== NEW CONTRACTS ==========\n";
    const Date today(1, 12, 2026);
    const std::size_t skisContract = service.rentEquipment("CL-001", "SKI-001", Date(20, 11, 2026), 7);
    const std::size_t bikeContract = service.rentEquipment("CL-002", "BIKE-001", today, 3);
    const std::size_t skatesContract = service.rentEquipment("CL-002", "SKATE-001", Date(10, 11, 2026), 5);
    printContracts(service);

    std::cout << "\n========== OVERDUE ON " << today << " ==========\n";
    for (std::size_t number : service.overdueContracts(today)) {
        const RentalContract& contract = service.findContract(number);
        std::cout << "#" << number << " " << service.findClient(contract.getClientId()).getFullName()
                  << ": " << contract.overdueDays(today) << " d.\n";
    }

    std::cout << "\n========== RETURN ==========\n";
    std::cout << "Fine policies:";
    for (const auto& policy : service.getFinePolicies()) {
        std::cout << " [" << policy->getName() << "]";
    }
    std::cout << '\n';
    std::cout << "Fine #" << skisContract << ": " << service.returnEquipment(skisContract, today) << '\n';
    std::cout << "Fine #" << skatesContract << ": " << service.returnEquipment(skatesContract, today) << '\n';
    std::cout << "Fine #" << bikeContract << " (major damage): "
              << service.returnEquipment(bikeContract, today.addDays(2), Damage::Major) << '\n';
    std::cout << "Fischer RC4 available: "
              << (service.findEquipment("SKI-001").isAvailable() ? "yes" : "no") << '\n';
    std::cout << "Total income: " << service.totalIncome() << '\n';

    std::cout << "\n========== ERRORS ==========\n";
    service.rentEquipment("CL-001", "SNOW-001", today, 2);
    try {
        service.rentEquipment("CL-002", "SNOW-001", today, 2);
    } catch (const RentalError& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    try {
        service.rentEquipment("CL-404", "SNOW-001", today, 2);
    } catch (const RentalError& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    try {
        service.returnEquipment(skisContract, today);
    } catch (const RentalError& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    try {
        service.addClient(Client("CL-003", "Sidorov Petr", "12345", "5012 345678"));
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
    }

    std::cout << "\n========== FILE ==========\n";
    const Repository repository("rental_data.txt");
    repository.save(service);
    std::cout << "Saved to " << repository.getFileName() << '\n';

    RentalService loaded;
    repository.load(loaded);
    std::cout << "Loaded: " << loaded.getInventory().size() << " equipment, "
              << loaded.getClients().size() << " clients, "
              << loaded.getContracts().size() << " contracts\n";
    std::cout << "Loaded income: " << loaded.totalIncome() << '\n';
    std::cout << *loaded.getInventory()[0];
    return 0;
}

/*
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
ctest --test-dir build-ninja --output-on-failure
*/
