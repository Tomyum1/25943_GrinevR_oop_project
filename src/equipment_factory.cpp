#include "equipment_factory.h"
#include "bicycle.h"
#include "rental_error.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

std::vector<std::string> EquipmentFactory::getTypes() {
    return {"bicycle", "skis", "snowboard", "skates"};
}

bool EquipmentFactory::hasType(const std::string& type) {
    for (const std::string& item : getTypes()) {
        if (item == type) {
            return true;
        }
    }
    return false;
}

std::unique_ptr<Equipment> EquipmentFactory::create(const std::string& type, const std::string& id,
                                                    const std::string& name, double pricePerDay, int size) {
    if (type == "bicycle") {
        return std::make_unique<Bicycle>(id, name, pricePerDay, size);
    }
    if (type == "skis") {
        return std::make_unique<Skis>(id, name, pricePerDay, size);
    }
    if (type == "snowboard") {
        return std::make_unique<Snowboard>(id, name, pricePerDay, size);
    }
    if (type == "skates") {
        return std::make_unique<Skates>(id, name, pricePerDay, size);
    }
    throw RentalError("Unknown equipment type: " + type);
}
