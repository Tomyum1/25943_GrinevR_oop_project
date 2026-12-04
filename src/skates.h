#pragma once

#include "equipment.h"

class Skates : public Equipment {
private:
    int bootSize_;

    static int normalizeBootSize(int bootSize);

public:
    static constexpr int DISCOUNT_DAYS = 5;
    static constexpr double DISCOUNT = 0.85;

    Skates(const std::string& id, const std::string& name, double pricePerDay, int bootSize);

    int getBootSize() const;
    void setBootSize(int bootSize);

    std::string getType() const override;
    double calculatePrice(int days) const override;
    int getSizeParameter() const override;
};
