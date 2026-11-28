#include "equipment.h"

#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<Equipment> inventory;
    inventory.emplace_back("BIKE-001", "Stels Navigator 500", "bicycle", 600.0);
    inventory.emplace_back("SKI-001", "Fischer RC4", "skis", 800.0);
    inventory.emplace_back("SNOW-001", "Burton Ripcord", "snowboard", 900.0);
    inventory.emplace_back("SKATE-001", "Bauer X-LP", "skates", 300.0);
    inventory.emplace_back("", "", "tent", 500.0);

    std::cout << "========== INVENTORY ==========\n";
    for (const Equipment& item : inventory) {
        item.print();
    }

    std::cout << "\n========== RENTAL PRICE ==========\n";
    const int periods[] = {1, 3, 7};
    for (const Equipment& item : inventory) {
        std::cout << item.getName() << ":";
        for (int days : periods) {
            std::cout << "  " << days << " d. = " << item.calculatePrice(days);
        }
        std::cout << '\n';
    }

    inventory[0].setAvailable(false);
    std::cout << "\nAfter rent: " << inventory[0].getName() << " available: "
              << (inventory[0].isAvailable() ? "yes" : "no") << '\n';

    try {
        Equipment broken("BAD-001", "Broken", "bicycle", -100.0);
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
    }

    try {
        inventory[1].calculatePrice(0);
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
    return 0;
}

/*
cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build-ninja
.\build-ninja\bin\rental_app.exe
*/
