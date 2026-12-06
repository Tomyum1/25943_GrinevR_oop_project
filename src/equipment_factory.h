#pragma once

#include "equipment.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class EquipmentFactory {
public:
    using Creator = std::function<std::unique_ptr<Equipment>(const std::string& id, const std::string& name,
                                                             double pricePerDay, int size)>;

private:
    std::map<std::string, Creator> creators_;

public:
    static EquipmentFactory createDefault();

    void registerType(const std::string& type, Creator creator);
    bool hasType(const std::string& type) const;
    std::vector<std::string> getTypes() const;

    std::unique_ptr<Equipment> create(const std::string& type, const std::string& id,
                                      const std::string& name, double pricePerDay, int size) const;
};
