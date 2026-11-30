#include <gtest/gtest.h>

#include "bicycle.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <memory>
#include <stdexcept>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<Equipment>);
static_assert(std::is_base_of_v<Equipment, Bicycle>);
static_assert(std::is_base_of_v<Equipment, Skis>);
static_assert(std::is_base_of_v<Equipment, Snowboard>);
static_assert(std::is_base_of_v<Equipment, Skates>);
static_assert(std::has_virtual_destructor_v<Equipment>);

TEST(EquipmentTest, EmptyIdAndNameAreReplaced) {
    const Bicycle bicycle("", "", 500.0, 20);

    EXPECT_EQ(bicycle.getId(), "UNKNOWN-ID");
    EXPECT_EQ(bicycle.getName(), "Unnamed equipment");
}

TEST(EquipmentTest, NegativePriceIsRejected) {
    EXPECT_THROW(Skis("SKI-001", "Skis", -1.0, 170), std::invalid_argument);

    Skis skis("SKI-001", "Skis", 800.0, 170);
    EXPECT_THROW(skis.setPricePerDay(-5.0), std::invalid_argument);
    EXPECT_DOUBLE_EQ(skis.getPricePerDay(), 800.0);
}

TEST(EquipmentTest, NonPositivePeriodIsRejected) {
    const Bicycle bicycle("BIKE-001", "Bike", 500.0, 20);

    EXPECT_THROW(bicycle.calculatePrice(0), std::invalid_argument);
    EXPECT_THROW(bicycle.calculatePrice(-3), std::invalid_argument);
}

TEST(EquipmentTest, NewEquipmentIsAvailable) {
    Snowboard snowboard("SNOW-001", "Board", 900.0, 155);

    EXPECT_TRUE(snowboard.isAvailable());
    snowboard.setAvailable(false);
    EXPECT_FALSE(snowboard.isAvailable());
}

TEST(BicycleTest, DiscountStartsFromThreeDays) {
    const Bicycle bicycle("BIKE-001", "Bike", 500.0, 20);

    EXPECT_DOUBLE_EQ(bicycle.calculatePrice(2), 1000.0);
    EXPECT_DOUBLE_EQ(bicycle.calculatePrice(3), 1350.0);
}

TEST(BicycleTest, FrameSizeIsLimited) {
    Bicycle bicycle("BIKE-001", "Bike", 500.0, 5);
    EXPECT_EQ(bicycle.getFrameSize(), 10);

    bicycle.setFrameSize(40);
    EXPECT_EQ(bicycle.getFrameSize(), 26);
}

TEST(SkisTest, DiscountStartsFromSevenDays) {
    const Skis skis("SKI-001", "Skis", 800.0, 170);

    EXPECT_DOUBLE_EQ(skis.calculatePrice(6), 4800.0);
    EXPECT_DOUBLE_EQ(skis.calculatePrice(7), 4480.0);
}

TEST(SkisTest, LengthIsLimited) {
    const Skis skis("SKI-001", "Skis", 800.0, 250);

    EXPECT_EQ(skis.getLength(), 210);
}

TEST(SnowboardTest, DiscountStartsFromSevenDays) {
    const Snowboard snowboard("SNOW-001", "Board", 900.0, 155);

    EXPECT_DOUBLE_EQ(snowboard.calculatePrice(6), 5400.0);
    EXPECT_DOUBLE_EQ(snowboard.calculatePrice(7), 5040.0);
}

TEST(SkatesTest, DiscountStartsFromFiveDays) {
    const Skates skates("SKATE-001", "Skates", 300.0, 42);

    EXPECT_DOUBLE_EQ(skates.calculatePrice(4), 1200.0);
    EXPECT_DOUBLE_EQ(skates.calculatePrice(5), 1275.0);
}

TEST(SkatesTest, BootSizeIsLimited) {
    Skates skates("SKATE-001", "Skates", 300.0, 20);
    EXPECT_EQ(skates.getBootSize(), 28);

    skates.setBootSize(50);
    EXPECT_EQ(skates.getBootSize(), 48);
}

TEST(PolymorphismTest, TypeIsChosenByRealObject) {
    std::vector<std::unique_ptr<Equipment>> inventory;
    inventory.push_back(std::make_unique<Bicycle>("B", "Bike", 100.0, 20));
    inventory.push_back(std::make_unique<Skis>("S", "Skis", 100.0, 170));
    inventory.push_back(std::make_unique<Snowboard>("N", "Board", 100.0, 155));
    inventory.push_back(std::make_unique<Skates>("K", "Skates", 100.0, 42));

    EXPECT_EQ(inventory[0]->getType(), "bicycle");
    EXPECT_EQ(inventory[1]->getType(), "skis");
    EXPECT_EQ(inventory[2]->getType(), "snowboard");
    EXPECT_EQ(inventory[3]->getType(), "skates");

    EXPECT_DOUBLE_EQ(inventory[0]->calculatePrice(5), 450.0);
    EXPECT_DOUBLE_EQ(inventory[1]->calculatePrice(5), 500.0);
    EXPECT_DOUBLE_EQ(inventory[3]->calculatePrice(5), 425.0);
}
