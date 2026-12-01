#include <gtest/gtest.h>

#include "date.h"

#include <stdexcept>

TEST(DateTest, WrongDatesAreRejected) {
    EXPECT_THROW(Date(0, 1, 2026), std::invalid_argument);
    EXPECT_THROW(Date(31, 4, 2026), std::invalid_argument);
    EXPECT_THROW(Date(29, 2, 2026), std::invalid_argument);
    EXPECT_THROW(Date(1, 13, 2026), std::invalid_argument);
    EXPECT_NO_THROW(Date(29, 2, 2024));
}

TEST(DateTest, DaysBetweenDates) {
    EXPECT_EQ(Date(1, 12, 2026).daysUntil(Date(10, 12, 2026)), 9);
    EXPECT_EQ(Date(28, 2, 2024).daysUntil(Date(1, 3, 2024)), 2);
    EXPECT_EQ(Date(31, 12, 2026).daysUntil(Date(1, 1, 2027)), 1);
    EXPECT_EQ(Date(10, 12, 2026).daysUntil(Date(1, 12, 2026)), -9);
}

TEST(DateTest, AddDaysCrossesMonthAndYear) {
    EXPECT_EQ(Date(28, 11, 2026).addDays(5), Date(3, 12, 2026));
    EXPECT_EQ(Date(30, 12, 2026).addDays(3), Date(2, 1, 2027));
    EXPECT_EQ(Date(28, 2, 2024).addDays(1), Date(29, 2, 2024));
    EXPECT_EQ(Date(1, 3, 2026).addDays(-1), Date(28, 2, 2026));
    EXPECT_EQ(Date(5, 5, 2026).addDays(0), Date(5, 5, 2026));
}

TEST(DateTest, ComparisonAndText) {
    EXPECT_TRUE(Date(1, 12, 2026) < Date(2, 12, 2026));
    EXPECT_TRUE(Date(1, 12, 2026) <= Date(1, 12, 2026));
    EXPECT_TRUE(Date(1, 12, 2026) != Date(1, 11, 2026));
    EXPECT_EQ(Date(5, 3, 2026).toString(), "05.03.2026");
}
