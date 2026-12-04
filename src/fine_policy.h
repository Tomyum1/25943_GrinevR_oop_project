#pragma once

#include "date.h"
#include "equipment.h"
#include "rental_contract.h"

#include <string>

enum class Damage {
    None,
    Minor,
    Major
};

class FinePolicy {
public:
    virtual ~FinePolicy() = default;

    virtual std::string getName() const = 0;
    virtual double calculate(const RentalContract& contract, const Equipment& equipment,
                             const Date& returnDate, Damage damage) const = 0;
};

class LateFinePolicy : public FinePolicy {
private:
    double rate_;
    int longDelayDays_;
    double longDelayFine_;

public:
    LateFinePolicy(double rate = 1.5, int longDelayDays = 10, double longDelayFine = 1000.0);

    std::string getName() const override;
    double calculate(const RentalContract& contract, const Equipment& equipment,
                     const Date& returnDate, Damage damage) const override;
};

class DamageFinePolicy : public FinePolicy {
private:
    int minorDays_;
    int majorDays_;

public:
    DamageFinePolicy(int minorDays = 3, int majorDays = 20);

    std::string getName() const override;
    double calculate(const RentalContract& contract, const Equipment& equipment,
                     const Date& returnDate, Damage damage) const override;
};
