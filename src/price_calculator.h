#pragma once

/// @file price_calculator.h
/// @brief Price calculation with the Decorator pattern.

#include "client.h"
#include "date.h"
#include "equipment.h"

#include <memory>
#include <string>

/// @brief Base class for price calculation.
class PriceCalculator {
public:
    virtual ~PriceCalculator() = default;

    /// @brief Calculates the rental price.
    /// @param equipment Rented item.
    /// @param client Client.
    /// @param startDate Day of issue.
    /// @param days Rental period.
    /// @return Price in rubles.
    virtual double calculate(const Equipment& equipment, const Client& client,
                             const Date& startDate, int days) const = 0;
    /// @return Text that lists all used price rules.
    virtual std::string describe() const = 0;
};

/// @brief Base price of the equipment without extra rules.
class BasePrice : public PriceCalculator {
public:
    /// @brief Returns the price from the equipment.
    double calculate(const Equipment& equipment, const Client& client,
                     const Date& startDate, int days) const override;
    /// @return Text base price.
    std::string describe() const override;
};

/// @brief Base class of decorators that change the price of an inner calculator.
class PriceDecorator : public PriceCalculator {
protected:
    /// Calculator that is wrapped by this decorator.
    std::unique_ptr<PriceCalculator> inner_;

public:
    /// @brief Wraps an inner calculator.
    /// @throws std::invalid_argument if inner is empty.
    explicit PriceDecorator(std::unique_ptr<PriceCalculator> inner);
};

/// @brief Makes the price higher in the high season and lower in the low season.
class SeasonalPrice : public PriceDecorator {
private:
    double highFactor_;
    double lowFactor_;

public:
    /// @brief Creates the decorator.
    /// @param inner Wrapped calculator.
    /// @param highFactor Price factor in the high season.
    /// @param lowFactor Price factor in the low season.
    SeasonalPrice(std::unique_ptr<PriceCalculator> inner, double highFactor = 1.2, double lowFactor = 0.9);

    /// @return True if the month is the high season for the type.
    static bool isHighSeason(const std::string& type, int month);
    /// @return True if the month is the low season for the type.
    static bool isLowSeason(const std::string& type, int month);
    /// @return Price factor for the type and month.
    double factor(const std::string& type, int month) const;

    /// @brief Inner price multiplied by the season factor.
    double calculate(const Equipment& equipment, const Client& client,
                     const Date& startDate, int days) const override;
    /// @return Description with the season rule.
    std::string describe() const override;
};

/// @brief Gives 5% discount to loyal clients and 15% to VIP clients.
class ClientLevelDiscount : public PriceDecorator {
public:
    /// @brief Creates the decorator around an inner calculator.
    explicit ClientLevelDiscount(std::unique_ptr<PriceCalculator> inner);

    /// @return Discount part for the client level.
    static double discount(ClientLevel level);

    /// @brief Inner price minus the client discount.
    double calculate(const Equipment& equipment, const Client& client,
                     const Date& startDate, int days) const override;
    /// @return Description with the client rule.
    std::string describe() const override;
};
