#pragma once

/// @file equipment.h
/// @brief Base class for all rental equipment.

#include <ostream>
#include <string>

/// @brief Abstract base class of rental equipment.
/// Stores the common data of every item: id, name, price per day and
/// availability. Derived classes define the type, the size and the price rules.
class Equipment {
    friend class RentalService;

private:
    std::string id_;
    std::string name_;
    double pricePerDay_;
    bool available_;

    static std::string normalizeId(const std::string& id);
    static std::string normalizeName(const std::string& name);
    static double normalizePrice(double pricePerDay);
    void normalize();
    double basePrice(int days) const;
    void setAvailable(bool available);

protected:
    /// @brief Price for the period with a discount for a long rent.
    /// @param days Rental period.
    /// @param discountDays Period from which the discount is given.
    /// @param discount Price factor with the discount.
    double priceWithDiscount(int days, int discountDays, double discount) const;

public:
    /// @brief Creates equipment with the common data.
    /// @param id Inventory number, for example BIKE-001.
    /// @param name Model name.
    /// @param pricePerDay Price for one day in rubles, must not be negative.
    Equipment(const std::string& id, const std::string& name, double pricePerDay);
    virtual ~Equipment() = default;

    /// @return Inventory number.
    const std::string& getId() const;
    /// @return Model name.
    const std::string& getName() const;
    /// @return Price for one day.
    double getPricePerDay() const;
    /// @return True if the item is not rented now.
    bool isAvailable() const;

    /// @brief Changes the model name.
    void setName(const std::string& name);
    /// @brief Changes the price for one day.
    /// @throws std::invalid_argument if the price is negative.
    void setPricePerDay(double pricePerDay);

    /// @return Type name, for example bicycle.
    virtual std::string getType() const = 0;
    /// @brief Calculates the rental price.
    /// @param days Rental period in days.
    /// @return Price in rubles.
    virtual double calculatePrice(int days) const = 0;
    /// @return Size of the item: frame, length or boot size.
    virtual int getSizeParameter() const = 0;
};

/// @brief Prints equipment to a stream.
std::ostream& operator<<(std::ostream& output, const Equipment& equipment);
