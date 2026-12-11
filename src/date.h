#pragma once

/// @file date.h
/// @brief Simple calendar date.

#include <ostream>
#include <string>

/// @brief Calendar date without time.
/// Used for rental periods. Days are counted from 01.01.1900.
class Date {
private:
    int day_;
    int month_;
    int year_;

    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);
    static void validate(int day, int month, int year);

public:
    /// @brief Creates the date 01.01.2000.
    Date();
    /// @brief Creates a date.
    /// @throws std::invalid_argument if the date does not exist.
    Date(int day, int month, int year);

    /// @return Day of month.
    int getDay() const;
    /// @return Month from 1 to 12.
    int getMonth() const;
    /// @return Year.
    int getYear() const;

    /// @return Number of days since 01.01.1900.
    int toDays() const;
    /// @return Number of days from this date to the other date.
    int daysUntil(const Date& other) const;
    /// @return New date moved by the given number of days.
    Date addDays(int days) const;
    /// @return Date in the form DD.MM.YYYY.
    std::string toString() const;

    /// @brief Compares two dates.
    bool operator==(const Date& other) const;
    /// @brief Checks that two dates are different.
    bool operator!=(const Date& other) const;
    /// @brief Checks that this date is earlier.
    bool operator<(const Date& other) const;
    /// @brief Checks that this date is earlier or the same.
    bool operator<=(const Date& other) const;
};

/// @brief Prints a date to a stream.
std::ostream& operator<<(std::ostream& output, const Date& date);
