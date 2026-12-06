#include <gtest/gtest.h>

#include "bicycle.h"
#include "price_calculator.h"
#include "skis.h"

#include <memory>
#include <stdexcept>
#include <type_traits>

static_assert(std::is_abstract_v<PriceCalculator>);
static_assert(std::is_base_of_v<PriceDecorator, SeasonalPrice>);
static_assert(std::is_base_of_v<PriceDecorator, ClientLevelDiscount>);

class PricingTest : public testing::Test {
protected:
    Bicycle bicycle{"BIKE-001", "Bike", 500.0, 20};
    Skis skis{"SKI-001", "Skis", 800.0, 170};
    Client regular{"CL-1", "Ivanov Ivan", "89131234567", "5012345678"};
    Client vip{"CL-2", "Petrova Maria", "89237654321", "5015112233", ClientLevel::Vip};
};

TEST_F(PricingTest, BasePriceUsesEquipment) {
    const BasePrice price;

    EXPECT_DOUBLE_EQ(price.calculate(bicycle, vip, Date(1, 7, 2026), 3), 1350.0);
}

TEST_F(PricingTest, SeasonDependsOnTypeAndMonth) {
    const SeasonalPrice price(std::make_unique<BasePrice>());

    EXPECT_DOUBLE_EQ(price.calculate(skis, regular, Date(10, 1, 2026), 1), 960.0);
    EXPECT_DOUBLE_EQ(price.calculate(skis, regular, Date(10, 7, 2026), 1), 720.0);
    EXPECT_DOUBLE_EQ(price.calculate(skis, regular, Date(10, 4, 2026), 1), 800.0);
    EXPECT_DOUBLE_EQ(price.calculate(bicycle, regular, Date(10, 7, 2026), 1), 600.0);
    EXPECT_DOUBLE_EQ(price.calculate(bicycle, regular, Date(10, 1, 2026), 1), 450.0);
}

TEST_F(PricingTest, ClientLevelDiscount) {
    const ClientLevelDiscount price(std::make_unique<BasePrice>());
    Client loyal = regular;
    loyal.setLevel(ClientLevel::Loyal);

    EXPECT_DOUBLE_EQ(price.calculate(skis, regular, Date(10, 4, 2026), 1), 800.0);
    EXPECT_DOUBLE_EQ(price.calculate(skis, loyal, Date(10, 4, 2026), 1), 760.0);
    EXPECT_DOUBLE_EQ(price.calculate(skis, vip, Date(10, 4, 2026), 1), 680.0);
}

TEST_F(PricingTest, DecoratorsAreCombined) {
    const SeasonalPrice price(std::make_unique<ClientLevelDiscount>(std::make_unique<BasePrice>()));

    EXPECT_DOUBLE_EQ(price.calculate(skis, vip, Date(10, 1, 2026), 7), 800.0 * 7 * 0.8 * 0.85 * 1.2);
    EXPECT_EQ(price.describe(), "base price + client level + season");
}

TEST_F(PricingTest, WrongDecoratorArguments) {
    EXPECT_THROW(SeasonalPrice(nullptr), std::invalid_argument);
    EXPECT_THROW(SeasonalPrice(std::make_unique<BasePrice>(), 0.0, 1.0), std::invalid_argument);
}
