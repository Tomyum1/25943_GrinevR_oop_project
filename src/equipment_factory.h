#pragma once

/// @file equipment_factory.h
/// @brief Simple Factory for equipment.

#include "equipment.h"

#include <memory>
#include <string>
#include <vector>

/// @brief Creates equipment by type name.
/// Used when data is loaded from a file and when a user adds new equipment.
class EquipmentFactory {
public:
    /// @return All supported type names.
    static std::vector<std::string> getTypes();
    /// @return True if the type is supported.
    static bool hasType(const std::string& type);

    /// @brief Creates an object of the right class.
    /// @param type Type name, for example skis.
    /// @param id Inventory number.
    /// @param name Model name.
    /// @param pricePerDay Price for one day.
    /// @param size Size parameter.
    /// @throws RentalError for an unknown type.
    static std::unique_ptr<Equipment> create(const std::string& type, const std::string& id,
                                             const std::string& name, double pricePerDay, int size);
};
