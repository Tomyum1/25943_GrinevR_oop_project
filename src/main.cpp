#include "bicycle.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<Equipment>);

int main() {
    std::vector<std::unique_ptr<Equipment>> inventory;
    inventory.push_back(std::make_unique<Bicycle>("BIKE-001", "Stels Navigator 500", 600.0, 20));
    inventory.push_back(std::make_unique<Bicycle>("BIKE-002", "Forward Sporting", 500.0, 30));
    inventory.push_back(std::make_unique<Skis>("SKI-001", "Fischer RC4", 800.0, 170));
    inventory.push_back(std::make_unique<Skis>("", "", 700.0, 250));
    inventory.push_back(std::make_unique<Snowboard>("SNOW-001", "Burton Ripcord", 900.0, 155));
    inventory.push_back(std::make_unique<Skates>("SKATE-001", "Bauer X-LP", 300.0, 42));

    std::cout << "========== INVENTORY ==========\n";
    for (const auto& item : inventory) {
        item->print();
    }

    std::cout << "\n========== RENTAL PRICE ==========\n";
    const int periods[] = {1, 3, 5, 7};
    for (const auto& item : inventory) {
        std::cout << item->getName() << " (" << item->getType() << "):";
        for (int days : periods) {
            std::cout << "  " << days << " d. = " << item->calculatePrice(days);
        }
        std::cout << '\n';
    }

    inventory[0]->setAvailable(false);
    std::cout << "\nAfter rent: " << inventory[0]->getName() << " available: "
              << (inventory[0]->isAvailable() ? "yes" : "no") << '\n';

    try {
        Bicycle broken("BAD-001", "Broken", -100.0, 20);
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
    }

    try {
        inventory[2]->calculatePrice(0);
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
