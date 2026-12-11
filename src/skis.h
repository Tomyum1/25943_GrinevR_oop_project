#pragma once

/// @file skis.h
/// @brief Skis equipment.

#include "equipment.h"

/// @brief Pair of skis for rent.
/// Gives a 20% discount when rented for 7 days or more.
class Skis : public Equipment {
private:
    int length_;

    static int normalizeLength(int length);

public:
    /// Number of days from which the discount is applied.
    static constexpr int DISCOUNT_DAYS = 7;
    /// Price factor used when the discount is applied.
    static constexpr double DISCOUNT = 0.8;

    /// @brief Creates pair of skis for rent.
    /// @param id Inventory number.
    /// @param name Model name.
    /// @param pricePerDay Price for one day in rubles.
    /// @param length Length in centimeters.
    Skis(const std::string& id, const std::string& name, double pricePerDay, int length);

    /// @return Length in centimeters.
    int getLength() const;
    /// @brief Changes the length in centimeters.
    void setLength(int length);

    /// @return Type name used in files and in the factory.
    std::string getType() const override;
    /// @brief Calculates the rental price with the long rent discount.
    double calculatePrice(int days) const override;
    /// @return The size parameter of this equipment.
    int getSizeParameter() const override;
};
