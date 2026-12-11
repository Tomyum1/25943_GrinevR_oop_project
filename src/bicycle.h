#pragma once

/// @file bicycle.h
/// @brief Bicycle equipment.

#include "equipment.h"

/// @brief Bicycle for rent.
/// Gives a 10% discount when rented for 3 days or more.
class Bicycle : public Equipment {
private:
    int frameSize_;

    static int normalizeFrameSize(int frameSize);

public:
    /// Number of days from which the discount is applied.
    static constexpr int DISCOUNT_DAYS = 3;
    /// Price factor used when the discount is applied.
    static constexpr double DISCOUNT = 0.9;

    /// @brief Creates bicycle for rent.
    /// @param id Inventory number.
    /// @param name Model name.
    /// @param pricePerDay Price for one day in rubles.
    /// @param frameSize Frame size in inches.
    Bicycle(const std::string& id, const std::string& name, double pricePerDay, int frameSize);

    /// @return Frame size in inches.
    int getFrameSize() const;
    /// @brief Changes the frame size in inches.
    void setFrameSize(int frameSize);

    /// @return Type name used in files and in the factory.
    std::string getType() const override;
    /// @brief Calculates the rental price with the long rent discount.
    double calculatePrice(int days) const override;
    /// @return The size parameter of this equipment.
    int getSizeParameter() const override;
};
