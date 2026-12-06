#include "equipment_factory.h"
#include "bicycle.h"
#include "rental_error.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <utility>

template <typename Type>
static std::unique_ptr<Equipment> makeEquipment(const std::string& id, const std::string& name,
                                                double pricePerDay, int size) {
    return std::make_unique<Type>(id, name, pricePerDay, size);
}

EquipmentFactory EquipmentFactory::createDefault() {
    EquipmentFactory factory;
    factory.registerType("bicycle", makeEquipment<Bicycle>);
    factory.registerType("skis", makeEquipment<Skis>);
    factory.registerType("snowboard", makeEquipment<Snowboard>);
    factory.registerType("skates", makeEquipment<Skates>);
    return factory;
}

void EquipmentFactory::registerType(const std::string& type, Creator creator) {
    if (type.empty() || !creator) {
        throw RentalError("Equipment type and creator must not be empty");
    }
    creators_[type] = std::move(creator);
}

bool EquipmentFactory::hasType(const std::string& type) const {
    return creators_.count(type) != 0;
}

std::vector<std::string> EquipmentFactory::getTypes() const {
    std::vector<std::string> types;
    for (const auto& item : creators_) {
        types.push_back(item.first);
    }
    return types;
}

std::unique_ptr<Equipment> EquipmentFactory::create(const std::string& type, const std::string& id,
                                                    const std::string& name, double pricePerDay,
                                                    int size) const {
    const auto found = creators_.find(type);
    if (found == creators_.end()) {
        throw RentalError("Unknown equipment type: " + type);
    }
    return found->second(id, name, pricePerDay, size);
}
