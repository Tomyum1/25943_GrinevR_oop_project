#pragma once

#include "date.h"
#include "rental_service.h"

#include <map>
#include <string>
#include <vector>

class RentalStatistics {
private:
    const RentalService& service_;

    static int overlapDays(const Date& firstStart, const Date& firstEnd,
                           const Date& secondStart, const Date& secondEnd);

public:
    explicit RentalStatistics(const RentalService& service);

    std::vector<double> incomeByMonth(int year) const;
    double incomeForYear(int year) const;
    std::map<std::string, double> utilizationByType(const Date& from, const Date& to) const;
    std::map<std::string, int> contractsByType() const;
    std::map<ClientLevel, double> incomeByClientLevel() const;
};
