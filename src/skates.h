#pragma once

/// @file skates.h
/// @brief Skates equipment.

#include "equipment.h"

/// @brief Pair of skates for rent.
/// Gives a 15% discount when rented for 5 days or more.
class Skates : public Equipment {
private:
    int bootSize_;

    static int normalizeBootSize(int bootSize);

public:
    /// Number of days from which the discount is applied.
    static constexpr int DISCOUNT_DAYS = 5;
    /// Price factor used when the discount is applied.
    static constexpr double DISCOUNT = 0.85;

    /// @brief Creates pair of skates for rent.
    /// @param id Inventory number.
    /// @param name Model name.
    /// @param pricePerDay Price for one day in rubles.
    /// @param bootSize Boot size.
    Skates(const std::string& id, const std::string& name, double pricePerDay, int bootSize);

    /// @return Boot size.
    int getBootSize() const;
    /// @brief Changes the boot size.
    void setBootSize(int bootSize);

    /// @return Type name used in files and in the factory.
    std::string getType() const override;
    /// @brief Calculates the rental price with the long rent discount.
    double calculatePrice(int days) const override;
    /// @return The size parameter of this equipment.
    int getSizeParameter() const override;
};
