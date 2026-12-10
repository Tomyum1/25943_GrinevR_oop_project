#include <gtest/gtest.h>

#include "bicycle.h"
#include "rental_error.h"
#include "rental_service.h"
#include "skis.h"

#include <memory>
#include <stdexcept>

TEST(IntervalTest, OverlapRules) {
    EXPECT_TRUE(Booking::intervalsOverlap(Date(1, 12, 2026), 5, Date(3, 12, 2026), 5));
    EXPECT_TRUE(Booking::intervalsOverlap(Date(3, 12, 2026), 1, Date(1, 12, 2026), 5));
    EXPECT_FALSE(Booking::intervalsOverlap(Date(1, 12, 2026), 5, Date(6, 12, 2026), 2));
    EXPECT_FALSE(Booking::intervalsOverlap(Date(6, 12, 2026), 2, Date(1, 12, 2026), 5));
}

class BookingTest : public testing::Test {
protected:
    RentalService service;

    void SetUp() override {
        service.addEquipment(std::make_unique<Bicycle>("BIKE-001", "Bike", 500.0, 20));
        service.addEquipment(std::make_unique<Skis>("SKI-001", "Skis", 800.0, 170));
        service.addClient(Client("CL-1", "Ivanov Ivan", "89131234567", "5012345678"));
        service.addClient(Client("CL-2", "Petrova Maria", "89237654321", "5015112233"));
    }
};

TEST_F(BookingTest, OverlappingBookingIsRejected) {
    service.bookEquipment("CL-1", "SKI-001", Date(10, 12, 2026), 5);

    EXPECT_THROW(service.bookEquipment("CL-2", "SKI-001", Date(12, 12, 2026), 3), RentalError);
    EXPECT_NO_THROW(service.bookEquipment("CL-2", "SKI-001", Date(15, 12, 2026), 3));
    EXPECT_NO_THROW(service.bookEquipment("CL-2", "BIKE-001", Date(12, 12, 2026), 3));
    EXPECT_FALSE(service.isFree("SKI-001", Date(14, 12, 2026), 1));
    EXPECT_TRUE(service.isFree("SKI-001", Date(20, 12, 2026), 1));
}

TEST_F(BookingTest, RentCannotTakeBookedPeriod) {
    service.bookEquipment("CL-1", "SKI-001", Date(10, 12, 2026), 5);

    EXPECT_THROW(service.rentEquipment("CL-2", "SKI-001", Date(8, 12, 2026), 3), RentalError);
    EXPECT_TRUE(service.findEquipment("SKI-001").isAvailable());
    EXPECT_NO_THROW(service.rentEquipment("CL-2", "SKI-001", Date(5, 12, 2026), 5));
}

TEST_F(BookingTest, BookingCannotTakeRentedPeriod) {
    service.rentEquipment("CL-1", "BIKE-001", Date(1, 12, 2026), 7);

    EXPECT_THROW(service.bookEquipment("CL-2", "BIKE-001", Date(5, 12, 2026), 2), RentalError);
    EXPECT_NO_THROW(service.bookEquipment("CL-2", "BIKE-001", Date(8, 12, 2026), 2));
}

TEST_F(BookingTest, IssueCreatesContract) {
    const std::size_t booking = service.bookEquipment("CL-1", "SKI-001", Date(10, 12, 2026), 7);
    const std::size_t contract = service.issueBooking(booking);

    EXPECT_EQ(service.findBooking(booking).getStatus(), BookingStatus::Issued);
    EXPECT_EQ(service.findContract(contract).getClientId(), "CL-1");
    EXPECT_DOUBLE_EQ(service.findContract(contract).getPrice(), 4480.0);
    EXPECT_FALSE(service.findEquipment("SKI-001").isAvailable());
    EXPECT_THROW(service.issueBooking(booking), RentalError);
}

TEST_F(BookingTest, CancelFreesPeriod) {
    const std::size_t booking = service.bookEquipment("CL-1", "SKI-001", Date(10, 12, 2026), 7);
    service.cancelBooking(booking);

    EXPECT_EQ(service.findBooking(booking).getStatus(), BookingStatus::Cancelled);
    EXPECT_TRUE(service.isFree("SKI-001", Date(10, 12, 2026), 7));
    EXPECT_THROW(service.cancelBooking(booking), RentalError);
    EXPECT_THROW(service.issueBooking(booking), RentalError);
}

TEST_F(BookingTest, WrongArguments) {
    EXPECT_THROW(service.bookEquipment("CL-404", "SKI-001", Date(10, 12, 2026), 1), RentalError);
    EXPECT_THROW(service.bookEquipment("CL-1", "NONE", Date(10, 12, 2026), 1), RentalError);
    EXPECT_THROW(service.bookEquipment("CL-1", "SKI-001", Date(10, 12, 2026), 0), std::invalid_argument);
    EXPECT_TRUE(service.getBookings().empty());
}

TEST_F(BookingTest, PriceCalculatorIsUsedForContracts) {
    service.updateClient("CL-2", "Petrova Maria", "89237654321", ClientLevel::Vip);
    service.setPriceCalculator(std::make_unique<ClientLevelDiscount>(std::make_unique<BasePrice>()));

    EXPECT_DOUBLE_EQ(service.quotePrice("CL-2", "SKI-001", Date(1, 4, 2026), 1), 680.0);
    const std::size_t number = service.rentEquipment("CL-2", "SKI-001", Date(1, 4, 2026), 1);
    EXPECT_DOUBLE_EQ(service.findContract(number).getPrice(), 680.0);
    EXPECT_THROW(service.setPriceCalculator(nullptr), RentalError);
}
