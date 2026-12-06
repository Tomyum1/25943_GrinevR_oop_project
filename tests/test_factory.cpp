#include <gtest/gtest.h>

#include "bicycle.h"
#include "equipment_factory.h"
#include "rental_error.h"

#include <memory>

TEST(FactoryTest, CreatesAllDefaultTypes) {
    const EquipmentFactory factory = EquipmentFactory::createDefault();

    for (const char* type : {"bicycle", "skis", "snowboard", "skates"}) {
        const auto item = factory.create(type, "ID", "Name", 100.0, 20);
        EXPECT_EQ(item->getType(), type);
    }
    EXPECT_EQ(factory.getTypes().size(), 4u);
}

TEST(FactoryTest, UnknownTypeIsRejected) {
    const EquipmentFactory factory = EquipmentFactory::createDefault();

    EXPECT_FALSE(factory.hasType("rocket"));
    EXPECT_THROW(factory.create("rocket", "ID", "Name", 100.0, 1), RentalError);
}

TEST(FactoryTest, NewTypeCanBeRegistered) {
    EquipmentFactory factory;
    factory.registerType("kids-bicycle", [](const std::string& id, const std::string& name,
                                            double price, int size) {
        return std::make_unique<Bicycle>(id, name, price * 0.5, size);
    });

    const auto item = factory.create("kids-bicycle", "KID-1", "Kids bike", 400.0, 12);
    EXPECT_DOUBLE_EQ(item->getPricePerDay(), 200.0);
    EXPECT_THROW(factory.registerType("", nullptr), RentalError);
}
