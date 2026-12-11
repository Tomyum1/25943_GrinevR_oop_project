#pragma once

/// @file rental_statistics.h
/// @brief Statistics for reports and charts.

#include "date.h"
#include "rental_service.h"

#include <map>
#include <string>
#include <vector>

/// @brief Calculates income and usage numbers from the service data.
class RentalStatistics {
private:
    const RentalService& service_;

    static int overlapDays(const Date& firstStart, const Date& firstEnd,
                           const Date& secondStart, const Date& secondEnd);

public:
    /// @brief Creates statistics for the given service.
    explicit RentalStatistics(const RentalService& service);

    /// @return Income for every month of the year.
    std::vector<double> incomeByMonth(int year) const;
    /// @return Income for the whole year.
    double incomeForYear(int year) const;
    /// @return Usage in percent for every equipment type in the period.
    std::map<std::string, double> utilizationByType(const Date& from, const Date& to) const;
    /// @return Number of contracts for every equipment type.
    std::map<std::string, int> contractsByType() const;
    /// @return Income for every client level.
    std::map<ClientLevel, double> incomeByClientLevel() const;
};
