#include <gtest/gtest.h>

#include "equipment_factory.h"
#include "rental_error.h"
#include "skates.h"

#include <memory>

TEST(FactoryTest, CreatesAllDefaultTypes) {
    for (const std::string& type : EquipmentFactory::getTypes()) {
        std::unique_ptr<Equipment> item = EquipmentFactory::create(type, "ID", "Name", 100.0, 20);
        EXPECT_EQ(item->getType(), type);
    }
    EXPECT_EQ(EquipmentFactory::getTypes().size(), 4u);
}

TEST(FactoryTest, UnknownTypeIsRejected) {
    EXPECT_TRUE(EquipmentFactory::hasType("skis"));
    EXPECT_FALSE(EquipmentFactory::hasType("rocket"));
    EXPECT_THROW(EquipmentFactory::create("rocket", "ID", "Name", 100.0, 1), RentalError);
}

TEST(FactoryTest, CreatedObjectHasRightClass) {
    std::unique_ptr<Equipment> item = EquipmentFactory::create("skates", "SKATE-1", "Bauer", 300.0, 42);

    EXPECT_NE(dynamic_cast<Skates*>(item.get()), nullptr);
    EXPECT_EQ(item->getSizeParameter(), 42);
    EXPECT_DOUBLE_EQ(item->getPricePerDay(), 300.0);
}
