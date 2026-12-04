#pragma once

#include <ostream>
#include <string>

class Date {
private:
    int day_;
    int month_;
    int year_;

    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);
    static void validate(int day, int month, int year);

public:
    Date();
    Date(int day, int month, int year);

    int getDay() const;
    int getMonth() const;
    int getYear() const;

    int toDays() const;
    int daysUntil(const Date& other) const;
    Date addDays(int days) const;
    std::string toString() const;

    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;
};

std::ostream& operator<<(std::ostream& output, const Date& date);
