#include <gtest/gtest.h>

#include "rental_contract.h"

#include <stdexcept>

TEST(ContractTest, KeepsIdsAndPrice) {
    const RentalContract contract(1, "CL-1", "BIKE-001", Date(1, 12, 2026), 3, 1350.0);

    EXPECT_EQ(contract.getClientId(), "CL-1");
    EXPECT_EQ(contract.getEquipmentId(), "BIKE-001");
    EXPECT_DOUBLE_EQ(contract.getPrice(), 1350.0);
    EXPECT_EQ(contract.getEndDate(), Date(4, 12, 2026));
    EXPECT_FALSE(contract.isClosed());
}

TEST(ContractTest, WrongPeriodIsRejected) {
    EXPECT_THROW(RentalContract(1, "CL-1", "BIKE-001", Date(1, 12, 2026), 0, 0.0),
                 std::invalid_argument);
}

TEST(ContractTest, CloseSavesReturnAndFine) {
    RentalContract contract(1, "CL-1", "SKI-001", Date(1, 12, 2026), 7, 4480.0);
    contract.close(Date(10, 12, 2026), 2400.0);

    EXPECT_TRUE(contract.isClosed());
    EXPECT_EQ(contract.getReturnDate(), Date(10, 12, 2026));
    EXPECT_DOUBLE_EQ(contract.getTotal(), 6880.0);
    EXPECT_THROW(contract.close(Date(11, 12, 2026), 0.0), std::logic_error);
}

TEST(ContractTest, ReturnBeforeStartIsRejected) {
    RentalContract contract(1, "CL-1", "SKI-001", Date(1, 12, 2026), 7, 4480.0);

    EXPECT_THROW(contract.close(Date(30, 11, 2026), 0.0), std::invalid_argument);
    EXPECT_FALSE(contract.isClosed());
}

TEST(ContractTest, OverdueDays) {
    RentalContract contract(1, "CL-1", "SKI-001", Date(20, 11, 2026), 7, 4480.0);

    EXPECT_FALSE(contract.isOverdue(Date(27, 11, 2026)));
    EXPECT_EQ(contract.overdueDays(Date(1, 12, 2026)), 4);

    contract.close(Date(1, 12, 2026), 0.0);
    EXPECT_FALSE(contract.isOverdue(Date(1, 12, 2026)));
    EXPECT_EQ(contract.overdueDays(Date(1, 12, 2026)), 0);
}
