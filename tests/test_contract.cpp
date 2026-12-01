#include <gtest/gtest.h>

#include "bicycle.h"
#include "client.h"
#include "rental_contract.h"
#include "skis.h"

#include <stdexcept>

class ContractTest : public testing::Test {
protected:
    Client client{"CL-1", "Ivanov Ivan", "89131234567", "5012345678"};
    Bicycle bicycle{"BIKE-001", "Bike", 500.0, 20};
    Skis skis{"SKI-001", "Skis", 800.0, 170};
};

TEST_F(ContractTest, ContractTakesEquipment) {
    const RentalContract contract(&client, &bicycle, Date(1, 12, 2026), 3);

    EXPECT_FALSE(bicycle.isAvailable());
    EXPECT_DOUBLE_EQ(contract.getPrice(), 1350.0);
    EXPECT_EQ(contract.getEndDate(), Date(4, 12, 2026));
    EXPECT_FALSE(contract.isClosed());
}

TEST_F(ContractTest, RentedEquipmentCannotBeRentedAgain) {
    const RentalContract contract(&client, &bicycle, Date(1, 12, 2026), 3);

    EXPECT_THROW(RentalContract(&client, &bicycle, Date(2, 12, 2026), 1), std::logic_error);
}

TEST_F(ContractTest, WrongArgumentsDoNotTakeEquipment) {
    EXPECT_THROW(RentalContract(nullptr, &bicycle, Date(1, 12, 2026), 3), std::invalid_argument);
    EXPECT_THROW(RentalContract(&client, &bicycle, Date(1, 12, 2026), 0), std::invalid_argument);
    EXPECT_TRUE(bicycle.isAvailable());
}

TEST_F(ContractTest, CloseReturnsEquipment) {
    RentalContract contract(&client, &skis, Date(1, 12, 2026), 7);
    contract.close();

    EXPECT_TRUE(contract.isClosed());
    EXPECT_TRUE(skis.isAvailable());
    EXPECT_THROW(contract.close(), std::logic_error);
}

TEST_F(ContractTest, OverdueDays) {
    RentalContract contract(&client, &skis, Date(20, 11, 2026), 7);

    EXPECT_FALSE(contract.isOverdue(Date(27, 11, 2026)));
    EXPECT_TRUE(contract.isOverdue(Date(1, 12, 2026)));
    EXPECT_EQ(contract.overdueDays(Date(1, 12, 2026)), 4);

    contract.close();
    EXPECT_FALSE(contract.isOverdue(Date(1, 12, 2026)));
    EXPECT_EQ(contract.overdueDays(Date(1, 12, 2026)), 0);
}

TEST_F(ContractTest, NumbersGrow) {
    const RentalContract first(&client, &bicycle, Date(1, 12, 2026), 1);
    const RentalContract second(&client, &skis, Date(1, 12, 2026), 1);

    EXPECT_GT(second.getNumber(), first.getNumber());
}
