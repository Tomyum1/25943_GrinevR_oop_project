#include "date.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int Date::daysInMonth(int month, int year) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

void Date::validate(int day, int month, int year) {
    if (year < 1900 || year > 2100) {
        throw std::invalid_argument("Year must be between 1900 and 2100");
    }
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Month must be between 1 and 12");
    }
    if (day < 1 || day > daysInMonth(month, year)) {
        throw std::invalid_argument("Day is out of range for this month");
    }
}

Date::Date() : day_(1), month_(1), year_(2000) {
}

Date::Date(int day, int month, int year) : day_(day), month_(month), year_(year) {
    validate(day_, month_, year_);
}

int Date::getDay() const { return day_; }
int Date::getMonth() const { return month_; }
int Date::getYear() const { return year_; }

int Date::toDays() const {
    int days = 0;
    for (int year = 1900; year < year_; ++year) {
        days += isLeapYear(year) ? 366 : 365;
    }
    for (int month = 1; month < month_; ++month) {
        days += daysInMonth(month, year_);
    }
    return days + day_ - 1;
}

int Date::daysUntil(const Date& other) const {
    return other.toDays() - toDays();
}

Date Date::addDays(int days) const {
    int day = day_;
    int month = month_;
    int year = year_;
    while (days > 0) {
        const int left = daysInMonth(month, year) - day;
        if (days <= left) {
            day += days;
            days = 0;
        } else {
            days -= left + 1;
            day = 1;
            if (++month > 12) {
                month = 1;
                ++year;
            }
        }
    }
    while (days < 0) {
        if (-days < day) {
            day += days;
            days = 0;
        } else {
            days += day;
            if (--month < 1) {
                month = 12;
                --year;
            }
            day = daysInMonth(month, year);
        }
    }
    return Date(day, month, year);
}

std::string Date::toString() const {
    std::ostringstream output;
    output << std::setfill('0') << std::setw(2) << day_ << '.'
           << std::setw(2) << month_ << '.' << year_;
    return output.str();
}

bool Date::operator==(const Date& other) const {
    return day_ == other.day_ && month_ == other.month_ && year_ == other.year_;
}

bool Date::operator!=(const Date& other) const { return !(*this == other); }
bool Date::operator<(const Date& other) const { return toDays() < other.toDays(); }
bool Date::operator<=(const Date& other) const { return !(other < *this); }

std::ostream& operator<<(std::ostream& output, const Date& date) {
    return output << date.toString();
}
