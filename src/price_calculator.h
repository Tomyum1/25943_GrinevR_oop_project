#pragma once

#include "client.h"
#include "date.h"
#include "equipment.h"

#include <memory>
#include <string>

class PriceCalculator {
public:
    virtual ~PriceCalculator() = default;

    virtual double calculate(const Equipment& equipment, const Client& client,
                             const Date& startDate, int days) const = 0;
    virtual std::string describe() const = 0;
};

class BasePrice : public PriceCalculator {
public:
    double calculate(const Equipment& equipment, const Client& client,
                     const Date& startDate, int days) const override;
    std::string describe() const override;
};

class PriceDecorator : public PriceCalculator {
private:
    std::unique_ptr<PriceCalculator> inner_;

protected:
    const PriceCalculator& inner() const;

public:
    explicit PriceDecorator(std::unique_ptr<PriceCalculator> inner);
};

class SeasonalPrice : public PriceDecorator {
private:
    double highFactor_;
    double lowFactor_;

public:
    SeasonalPrice(std::unique_ptr<PriceCalculator> inner, double highFactor = 1.2, double lowFactor = 0.9);

    static bool isHighSeason(const std::string& type, int month);
    static bool isLowSeason(const std::string& type, int month);
    double factor(const std::string& type, int month) const;

    double calculate(const Equipment& equipment, const Client& client,
                     const Date& startDate, int days) const override;
    std::string describe() const override;
};

class ClientLevelDiscount : public PriceDecorator {
public:
    explicit ClientLevelDiscount(std::unique_ptr<PriceCalculator> inner);

    static double discount(ClientLevel level);

    double calculate(const Equipment& equipment, const Client& client,
                     const Date& startDate, int days) const override;
    std::string describe() const override;
};
