#include <gtest/gtest.h>

#include "bicycle.h"
#include "rental_error.h"
#include "rental_service.h"
#include "skis.h"

#include <memory>
#include <stdexcept>

class ServiceTest : public testing::Test {
protected:
    RentalService service;

    void SetUp() override {
        service.addEquipment(std::make_unique<Bicycle>("BIKE-001", "Bike", 500.0, 20));
        service.addEquipment(std::make_unique<Skis>("SKI-001", "Skis", 800.0, 170));
        service.addClient(Client("CL-1", "Ivanov Ivan", "89131234567", "5012345678"));
        service.addClient(Client("CL-2", "Petrova Maria", "89237654321", "5015112233"));
        service.addFinePolicy(std::make_unique<LateFinePolicy>());
        service.addFinePolicy(std::make_unique<DamageFinePolicy>());
    }
};

TEST_F(ServiceTest, DuplicatesAreRejected) {
    EXPECT_THROW(service.addEquipment(std::make_unique<Skis>("SKI-001", "Other", 100.0, 150)),
                 RentalError);
    EXPECT_THROW(service.addClient(Client("CL-1", "Other", "89990000000", "1111222222")),
                 RentalError);
    EXPECT_THROW(service.addClient(Client("CL-3", "Other", "89990000000", "5012345678")),
                 RentalError);
}

TEST_F(ServiceTest, UnknownIdsAreRejected) {
    EXPECT_THROW(service.findEquipment("NONE"), RentalError);
    EXPECT_THROW(service.findClient("NONE"), RentalError);
    EXPECT_THROW(service.findContract(42), RentalError);
    EXPECT_THROW(service.rentEquipment("NONE", "BIKE-001", Date(1, 12, 2026), 1), RentalError);
    EXPECT_TRUE(service.findEquipment("BIKE-001").isAvailable());
}

TEST_F(ServiceTest, RentTakesEquipment) {
    const std::size_t number = service.rentEquipment("CL-1", "BIKE-001", Date(1, 12, 2026), 3);

    EXPECT_EQ(number, 1u);
    EXPECT_FALSE(service.findEquipment("BIKE-001").isAvailable());
    EXPECT_DOUBLE_EQ(service.findContract(number).getPrice(), 1350.0);
    EXPECT_THROW(service.rentEquipment("CL-2", "BIKE-001", Date(2, 12, 2026), 1), RentalError);
}

TEST_F(ServiceTest, WrongPeriodDoesNotCreateContract) {
    EXPECT_THROW(service.rentEquipment("CL-1", "BIKE-001", Date(1, 12, 2026), 0),
                 std::invalid_argument);
    EXPECT_TRUE(service.getContracts().empty());
    EXPECT_TRUE(service.findEquipment("BIKE-001").isAvailable());
}

TEST_F(ServiceTest, ReturnInTimeHasNoFine) {
    const std::size_t number = service.rentEquipment("CL-1", "SKI-001", Date(1, 12, 2026), 7);

    EXPECT_DOUBLE_EQ(service.returnEquipment(number, Date(8, 12, 2026)), 0.0);
    EXPECT_TRUE(service.findEquipment("SKI-001").isAvailable());
    EXPECT_THROW(service.returnEquipment(number, Date(9, 12, 2026)), RentalError);
}

TEST_F(ServiceTest, LateReturnHasFine) {
    const std::size_t number = service.rentEquipment("CL-1", "SKI-001", Date(1, 12, 2026), 7);

    EXPECT_DOUBLE_EQ(service.returnEquipment(number, Date(10, 12, 2026)), 2 * 800.0 * 1.5);
}

TEST_F(ServiceTest, FinesFromAllPoliciesAreAdded) {
    const std::size_t number = service.rentEquipment("CL-1", "BIKE-001", Date(1, 12, 2026), 1);

    EXPECT_DOUBLE_EQ(service.calculateFine(number, Date(4, 12, 2026), Damage::Minor),
                     2 * 500.0 * 1.5 + 3 * 500.0);
    EXPECT_FALSE(service.findContract(number).isClosed());
    EXPECT_DOUBLE_EQ(service.returnEquipment(number, Date(4, 12, 2026), Damage::Minor), 3000.0);
    EXPECT_DOUBLE_EQ(service.findContract(number).getFine(), 3000.0);
}

TEST(ServiceWithoutPolicyTest, NoPoliciesMeansNoFine) {
    RentalService service;
    service.addEquipment(std::make_unique<Bicycle>("BIKE-001", "Bike", 500.0, 20));
    service.addClient(Client("CL-1", "Ivanov Ivan", "89131234567", "5012345678"));
    const std::size_t number = service.rentEquipment("CL-1", "BIKE-001", Date(1, 12, 2026), 1);

    EXPECT_DOUBLE_EQ(service.returnEquipment(number, Date(20, 12, 2026), Damage::Major), 0.0);
    EXPECT_THROW(service.addFinePolicy(nullptr), RentalError);
}

TEST_F(ServiceTest, OverdueAndClientLists) {
    const std::size_t first = service.rentEquipment("CL-1", "SKI-001", Date(20, 11, 2026), 7);
    const std::size_t second = service.rentEquipment("CL-2", "BIKE-001", Date(30, 11, 2026), 3);

    const auto overdue = service.overdueContracts(Date(1, 12, 2026));
    ASSERT_EQ(overdue.size(), 1u);
    EXPECT_EQ(overdue[0], first);

    const auto own = service.clientContracts("CL-2");
    ASSERT_EQ(own.size(), 1u);
    EXPECT_EQ(own[0], second);
}

TEST_F(ServiceTest, IncomeIncludesFines) {
    const std::size_t number = service.rentEquipment("CL-1", "SKI-001", Date(1, 12, 2026), 7);
    service.rentEquipment("CL-2", "BIKE-001", Date(1, 12, 2026), 2);
    service.returnEquipment(number, Date(9, 12, 2026));

    EXPECT_DOUBLE_EQ(service.totalIncome(), 4480.0 + 1200.0 + 1000.0);
}
