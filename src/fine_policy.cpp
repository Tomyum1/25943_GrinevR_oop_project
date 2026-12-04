#include "fine_policy.h"

#include <cmath>
#include <stdexcept>

LateFinePolicy::LateFinePolicy(double rate, int longDelayDays, double longDelayFine)
    : rate_(rate), longDelayDays_(longDelayDays), longDelayFine_(longDelayFine) {
    if (!std::isfinite(rate_) || rate_ < 0.0 || longDelayDays_ < 0 ||
            !std::isfinite(longDelayFine_) || longDelayFine_ < 0.0) {
        throw std::invalid_argument("Late fine parameters must be non-negative");
    }
}

std::string LateFinePolicy::getName() const { return "late return"; }

double LateFinePolicy::calculate(const RentalContract& contract, const Equipment& equipment,
                                 const Date& returnDate, Damage) const {
    const int delay = contract.overdueDays(returnDate);
    if (delay <= 0) {
        return 0.0;
    }
    double fine = delay * equipment.getPricePerDay() * rate_;
    if (delay > longDelayDays_) {
        fine += longDelayFine_;
    }
    return fine;
}

DamageFinePolicy::DamageFinePolicy(int minorDays, int majorDays)
    : minorDays_(minorDays), majorDays_(majorDays) {
    if (minorDays_ < 0 || majorDays_ < minorDays_) {
        throw std::invalid_argument("Damage fine parameters are wrong");
    }
}

std::string DamageFinePolicy::getName() const { return "damage"; }

double DamageFinePolicy::calculate(const RentalContract&, const Equipment& equipment,
                                   const Date&, Damage damage) const {
    switch (damage) {
    case Damage::Minor:
        return minorDays_ * equipment.getPricePerDay();
    case Damage::Major:
        return majorDays_ * equipment.getPricePerDay();
    case Damage::None:
        break;
    }
    return 0.0;
}
