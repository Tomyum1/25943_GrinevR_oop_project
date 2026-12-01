#include "bicycle.h"
#include "client.h"
#include "date.h"
#include "rental_contract.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<std::unique_ptr<Equipment>> inventory;
    inventory.push_back(std::make_unique<Bicycle>("BIKE-001", "Stels Navigator 500", 600.0, 20));
    inventory.push_back(std::make_unique<Skis>("SKI-001", "Fischer RC4", 800.0, 170));
    inventory.push_back(std::make_unique<Snowboard>("SNOW-001", "Burton Ripcord", 900.0, 155));
    inventory.push_back(std::make_unique<Skates>("SKATE-001", "Bauer X-LP", 300.0, 42));

    std::vector<Client> clients;
    clients.emplace_back("CL-001", "Ivanov Ivan", "8 (913) 123-45-67", "5012 345678");
    clients.emplace_back("CL-002", "Petrova Maria", "+7 923 765 43 21", "5015 112233");

    std::cout << "========== CLIENTS ==========\n";
    for (const Client& client : clients) {
        client.print();
    }

    std::cout << "\n========== NEW CONTRACTS ==========\n";
    const Date today(1, 12, 2026);
    std::vector<RentalContract> contracts;
    contracts.emplace_back(&clients[0], inventory[1].get(), Date(20, 11, 2026), 7);
    contracts.emplace_back(&clients[1], inventory[0].get(), today, 3);
    contracts.emplace_back(&clients[1], inventory[3].get(), Date(28, 11, 2026), 5);
    for (const RentalContract& contract : contracts) {
        contract.print();
    }

    std::cout << "\n========== OVERDUE ON " << today.toString() << " ==========\n";
    for (const RentalContract& contract : contracts) {
        if (contract.isOverdue(today)) {
            std::cout << "#" << contract.getNumber() << " " << contract.getClient().getFullName()
                      << ": " << contract.overdueDays(today) << " d.\n";
        }
    }

    std::cout << "\n========== RETURN ==========\n";
    contracts[0].close();
    std::cout << inventory[1]->getName() << " available: "
              << (inventory[1]->isAvailable() ? "yes" : "no") << '\n';

    std::cout << "\n========== ERRORS ==========\n";
    try {
        RentalContract busy(&clients[0], inventory[0].get(), today, 2);
    } catch (const std::logic_error& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    try {
        Client wrong("CL-003", "Sidorov Petr", "12345", "5012 345678");
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    try {
        Date wrong(30, 2, 2026);
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    return 0;
}

/*
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
ctest --test-dir build-ninja --output-on-failure
*/
