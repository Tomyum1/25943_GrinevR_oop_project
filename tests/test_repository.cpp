#include <gtest/gtest.h>

#include "bicycle.h"
#include "rental_error.h"
#include "repository.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>

class RepositoryTest : public testing::Test {
protected:
    const std::string fileName = "test_rental_data.txt";
    RentalService service;

    void SetUp() override {
        service.addEquipment(std::make_unique<Bicycle>("BIKE-001", "Stels Navigator 500", 600.0, 20));
        service.addEquipment(std::make_unique<Skis>("SKI-001", "Fischer RC4", 812.5, 170));
        service.addEquipment(std::make_unique<Snowboard>("SNOW-001", "Burton \"Ripcord\"", 900.0, 155));
        service.addEquipment(std::make_unique<Skates>("SKATE-001", "Bauer X-LP", 300.0, 42));
        service.addClient(Client("CL-1", "Ivanov Ivan", "89131234567", "5012345678"));
        service.addClient(Client("CL-2", "Petrova Maria", "89237654321", "5015112233", ClientLevel::Vip));
        service.addFinePolicy(std::make_unique<LateFinePolicy>());
    }

    void TearDown() override {
        std::remove(fileName.c_str());
    }
};

TEST_F(RepositoryTest, SaveAndLoadKeepData) {
    const std::size_t closed = service.rentEquipment("CL-1", "SKI-001", Date(1, 12, 2026), 7);
    service.rentEquipment("CL-2", "BIKE-001", Date(2, 12, 2026), 3);
    service.returnEquipment(closed, Date(10, 12, 2026));
    service.bookEquipment("CL-1", "SNOW-001", Date(20, 12, 2026), 3);
    const std::size_t cancelled = service.bookEquipment("CL-2", "SKATE-001", Date(20, 12, 2026), 3);
    service.cancelBooking(cancelled);

    const Repository repository(fileName);
    repository.save(service);
    RentalService loaded;
    repository.load(loaded);

    ASSERT_EQ(loaded.getInventory().size(), 4u);
    ASSERT_EQ(loaded.getClients().size(), 2u);
    ASSERT_EQ(loaded.getContracts().size(), 2u);

    EXPECT_EQ(loaded.findEquipment("SNOW-001").getName(), "Burton \"Ripcord\"");
    EXPECT_EQ(loaded.findEquipment("SKI-001").getType(), "skis");
    EXPECT_DOUBLE_EQ(loaded.findEquipment("SKI-001").getPricePerDay(), 812.5);
    EXPECT_EQ(loaded.findEquipment("SKATE-001").getSizeParameter(), 42);
    EXPECT_EQ(loaded.findClient("CL-2").getPhone(), "+79237654321");
    EXPECT_EQ(loaded.findClient("CL-2").getLevel(), ClientLevel::Vip);
    ASSERT_EQ(loaded.getBookings().size(), 2u);
    EXPECT_TRUE(loaded.findBooking(1).isActive());
    EXPECT_EQ(loaded.findBooking(2).getStatus(), BookingStatus::Cancelled);
    EXPECT_FALSE(loaded.isFree("SNOW-001", Date(21, 12, 2026), 1));
    EXPECT_EQ(loaded.bookEquipment("CL-2", "SNOW-001", Date(23, 12, 2026), 1), 3u);

    const RentalContract& contract = loaded.findContract(closed);
    EXPECT_TRUE(contract.isClosed());
    EXPECT_EQ(contract.getReturnDate(), Date(10, 12, 2026));
    EXPECT_DOUBLE_EQ(contract.getFine(), service.findContract(closed).getFine());
    EXPECT_DOUBLE_EQ(loaded.totalIncome(), service.totalIncome());
}

TEST_F(RepositoryTest, AvailabilityIsRestoredFromContracts) {
    service.rentEquipment("CL-1", "BIKE-001", Date(1, 12, 2026), 3);

    const Repository repository(fileName);
    repository.save(service);
    RentalService loaded;
    repository.load(loaded);

    EXPECT_FALSE(loaded.findEquipment("BIKE-001").isAvailable());
    EXPECT_TRUE(loaded.findEquipment("SKI-001").isAvailable());
    EXPECT_EQ(loaded.rentEquipment("CL-2", "SKI-001", Date(1, 12, 2026), 1), 2u);
}

TEST_F(RepositoryTest, LoadNeedsEmptyService) {
    const Repository repository(fileName);
    repository.save(service);

    EXPECT_THROW(repository.load(service), RentalError);
}

TEST_F(RepositoryTest, MissingFileIsReported) {
    const Repository repository("no_such_file.txt");
    RentalService loaded;

    EXPECT_THROW(repository.load(loaded), RentalError);
    EXPECT_THROW(Repository(""), RentalError);
}

TEST_F(RepositoryTest, BrokenFileIsReported) {
    {
        std::ofstream output(fileName);
        output << "EQUIPMENT 1\nrocket \"R-1\" \"Rocket\" 100 10\n";
    }
    const Repository repository(fileName);
    RentalService loaded;

    EXPECT_THROW(repository.load(loaded), RentalError);
}

TEST(OutputTest, OperatorsPrintObjects) {
    std::ostringstream output;
    output << Date(5, 3, 2026) << '|' << Bicycle("BIKE-001", "Bike", 500.0, 20);

    EXPECT_NE(output.str().find("05.03.2026|"), std::string::npos);
    EXPECT_NE(output.str().find("Type: bicycle"), std::string::npos);
}

TEST(DemoDataTest, DemoFileIsLoaded) {
    RentalService service;
    Repository(DEMO_FILE).load(service);

    EXPECT_EQ(service.getInventory().size(), 7u);
    EXPECT_EQ(service.getClients().size(), 3u);
    EXPECT_EQ(service.getContracts().size(), 26u);
    EXPECT_EQ(service.getBookings().size(), 3u);
    EXPECT_FALSE(service.findEquipment("SNOW-001").isAvailable());
}
