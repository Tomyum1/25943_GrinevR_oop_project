#pragma once

/// @file fine_policy.h
/// @brief Fine rules for the Strategy pattern.

#include "date.h"
#include "equipment.h"
#include "rental_contract.h"

#include <string>

/// @brief Condition of the item on return.
enum class Damage {
    None,
    Minor,
    Major
};

/// @brief Base class for fine rules.
/// The service sums the fines of all added policies.
class FinePolicy {
public:
    virtual ~FinePolicy() = default;

    /// @return Name of the rule.
    virtual std::string getName() const = 0;
    /// @brief Calculates the fine of this rule.
    /// @param contract Contract that is being closed.
    /// @param equipment Returned item.
    /// @param returnDate Day of return.
    /// @param damage Condition of the item.
    /// @return Fine in rubles.
    virtual double calculate(const RentalContract& contract, const Equipment& equipment,
                             const Date& returnDate, Damage damage) const = 0;
};

/// @brief Fine for a late return.
/// Each overdue day costs rate * price per day, a long delay adds a fixed fine.
class LateFinePolicy : public FinePolicy {
private:
    double rate_;
    int longDelayDays_;
    double longDelayFine_;

public:
    /// @brief Creates the rule.
    /// @param rate Part of the day price for one overdue day.
    /// @param longDelayDays Delay after which the fixed fine is added.
    /// @param longDelayFine Fixed fine for a long delay.
    LateFinePolicy(double rate = 1.5, int longDelayDays = 10, double longDelayFine = 1000.0);

    /// @return Name of the rule.
    std::string getName() const override;
    /// @brief Calculates the fine for the delay.
    double calculate(const RentalContract& contract, const Equipment& equipment,
                     const Date& returnDate, Damage damage) const override;
};

/// @brief Fine for a damaged item, counted in days of rent.
class DamageFinePolicy : public FinePolicy {
private:
    int minorDays_;
    int majorDays_;

public:
    /// @brief Creates the rule.
    /// @param minorDays Days of rent for minor damage.
    /// @param majorDays Days of rent for major damage.
    DamageFinePolicy(int minorDays = 3, int majorDays = 20);

    /// @return Name of the rule.
    std::string getName() const override;
    /// @brief Calculates the fine for the damage.
    double calculate(const RentalContract& contract, const Equipment& equipment,
                     const Date& returnDate, Damage damage) const override;
};
