#include <gtest/gtest.h>

#include "bicycle.h"
#include "rental_statistics.h"
#include "skis.h"

#include <memory>
#include <stdexcept>

class StatisticsTest : public testing::Test {
protected:
    RentalService service;

    void SetUp() override {
        service.addEquipment(std::make_unique<Bicycle>("BIKE-001", "Bike", 100.0, 20));
        service.addEquipment(std::make_unique<Bicycle>("BIKE-002", "Bike 2", 100.0, 20));
        service.addEquipment(std::make_unique<Skis>("SKI-001", "Skis", 200.0, 170));
        service.addClient(Client("CL-1", "Ivanov Ivan", "89131234567", "5012345678", ClientLevel::Vip));
        service.addClient(Client("CL-2", "Petrova Maria", "89237654321", "5015112233"));

        const std::size_t first = service.rentEquipment("CL-1", "BIKE-001", Date(1, 3, 2026), 2);
        service.returnEquipment(first, Date(3, 3, 2026));
        const std::size_t second = service.rentEquipment("CL-2", "SKI-001", Date(10, 3, 2026), 1);
        service.returnEquipment(second, Date(11, 3, 2026));
        const std::size_t third = service.rentEquipment("CL-2", "BIKE-001", Date(5, 4, 2026), 1);
        service.returnEquipment(third, Date(6, 4, 2026));
    }
};

TEST_F(StatisticsTest, IncomeByMonth) {
    const RentalStatistics statistics(service);
    const auto income = statistics.incomeByMonth(2026);

    ASSERT_EQ(income.size(), 12u);
    EXPECT_DOUBLE_EQ(income[2], 400.0);
    EXPECT_DOUBLE_EQ(income[3], 100.0);
    EXPECT_DOUBLE_EQ(income[0], 0.0);
    EXPECT_DOUBLE_EQ(statistics.incomeForYear(2026), 500.0);
    EXPECT_DOUBLE_EQ(statistics.incomeForYear(2025), 0.0);
}

TEST_F(StatisticsTest, UtilizationByType) {
    const RentalStatistics statistics(service);
    const auto usage = statistics.utilizationByType(Date(1, 3, 2026), Date(11, 3, 2026));

    EXPECT_DOUBLE_EQ(usage.at("bicycle"), 100.0 * 2 / 20);
    EXPECT_DOUBLE_EQ(usage.at("skis"), 100.0 * 1 / 10);
    EXPECT_THROW(statistics.utilizationByType(Date(1, 3, 2026), Date(1, 3, 2026)), std::invalid_argument);
}

TEST_F(StatisticsTest, CountsAndLevels) {
    const RentalStatistics statistics(service);

    EXPECT_EQ(statistics.contractsByType().at("bicycle"), 2);
    EXPECT_DOUBLE_EQ(statistics.incomeByClientLevel().at(ClientLevel::Vip), 200.0);
    EXPECT_DOUBLE_EQ(statistics.incomeByClientLevel().at(ClientLevel::Regular), 300.0);
}
