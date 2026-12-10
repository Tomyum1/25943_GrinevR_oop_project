#pragma once

#include "equipment.h"

#include <memory>
#include <string>
#include <vector>

class EquipmentFactory {
public:
    static std::vector<std::string> getTypes();
    static bool hasType(const std::string& type);

    static std::unique_ptr<Equipment> create(const std::string& type, const std::string& id,
                                             const std::string& name, double pricePerDay, int size);
};
