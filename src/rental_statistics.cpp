#include "rental_statistics.h"

#include <algorithm>
#include <stdexcept>

RentalStatistics::RentalStatistics(const RentalService& service) : service_(service) {
}

int RentalStatistics::overlapDays(const Date& firstStart, const Date& firstEnd,
                                  const Date& secondStart, const Date& secondEnd) {
    const int start = std::max(firstStart.toDays(), secondStart.toDays());
    const int end = std::min(firstEnd.toDays(), secondEnd.toDays());
    return std::max(0, end - start);
}

std::vector<double> RentalStatistics::incomeByMonth(int year) const {
    std::vector<double> income(12, 0.0);
    for (const RentalContract& contract : service_.getContracts()) {
        if (contract.getStartDate().getYear() == year) {
            income[static_cast<std::size_t>(contract.getStartDate().getMonth() - 1)] += contract.getTotal();
        }
    }
    return income;
}

double RentalStatistics::incomeForYear(int year) const {
    double total = 0.0;
    for (double value : incomeByMonth(year)) {
        total += value;
    }
    return total;
}

std::map<std::string, double> RentalStatistics::utilizationByType(const Date& from, const Date& to) const {
    if (!(from < to)) {
        throw std::invalid_argument("Statistics period is empty");
    }
    const int periodDays = from.daysUntil(to);

    std::map<std::string, int> itemCount;
    std::map<std::string, int> busyDays;
    for (const auto& item : service_.getInventory()) {
        ++itemCount[item->getType()];
        busyDays[item->getType()] += 0;
    }
    for (const RentalContract& contract : service_.getContracts()) {
        const std::string type = service_.findEquipment(contract.getEquipmentId()).getType();
        Date end = contract.getEndDate();
        if (contract.isClosed()) {
            end = contract.getReturnDate();
        } else if (end < to) {
            end = to;
        }
        busyDays[type] += overlapDays(contract.getStartDate(), end, from, to);
    }

    std::map<std::string, double> utilization;
    for (const auto& item : itemCount) {
        const double capacity = static_cast<double>(item.second) * periodDays;
        utilization[item.first] = std::min(100.0, 100.0 * busyDays[item.first] / capacity);
    }
    return utilization;
}

std::map<std::string, int> RentalStatistics::contractsByType() const {
    std::map<std::string, int> count;
    for (const RentalContract& contract : service_.getContracts()) {
        ++count[service_.findEquipment(contract.getEquipmentId()).getType()];
    }
    return count;
}

std::map<ClientLevel, double> RentalStatistics::incomeByClientLevel() const {
    std::map<ClientLevel, double> income;
    for (const RentalContract& contract : service_.getContracts()) {
        income[service_.findClient(contract.getClientId()).getLevel()] += contract.getTotal();
    }
    return income;
}
