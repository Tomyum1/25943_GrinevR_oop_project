#include <gtest/gtest.h>

#include "client.h"

#include <stdexcept>

TEST(ClientTest, PhoneIsNormalized) {
    const Client first("CL-1", "Ivanov Ivan", "8 (913) 123-45-67", "5012345678");
    const Client second("CL-2", "Petrova Maria", "+7 923 765 43 21", "5012345678");

    EXPECT_EQ(first.getPhone(), "+79131234567");
    EXPECT_EQ(second.getPhone(), "+79237654321");
}

TEST(ClientTest, PassportIsNormalized) {
    const Client client("CL-1", "Ivanov Ivan", "89131234567", "50-12 345 678");

    EXPECT_EQ(client.getPassport(), "5012 345678");
}

TEST(ClientTest, WrongDataIsRejected) {
    EXPECT_THROW(Client("CL-1", "", "89131234567", "5012345678"), std::invalid_argument);
    EXPECT_THROW(Client("CL-1", "Ivanov Ivan", "12345", "5012345678"), std::invalid_argument);
    EXPECT_THROW(Client("CL-1", "Ivanov Ivan", "89131234567", "501234"), std::invalid_argument);
}

TEST(ClientTest, LevelNames) {
    Client client("CL-1", "Ivanov Ivan", "89131234567", "5012345678");
    EXPECT_EQ(client.getLevel(), ClientLevel::Regular);

    client.setLevel(ClientLevel::Vip);
    EXPECT_EQ(levelName(client.getLevel()), "vip");
    EXPECT_EQ(levelFromName("loyal"), ClientLevel::Loyal);
    EXPECT_THROW(levelFromName("gold"), std::invalid_argument);
}

TEST(ClientTest, SetPhoneKeepsOldValueOnError) {
    Client client("CL-1", "Ivanov Ivan", "89131234567", "5012345678");

    EXPECT_THROW(client.setPhone("000"), std::invalid_argument);
    EXPECT_EQ(client.getPhone(), "+79131234567");
}
