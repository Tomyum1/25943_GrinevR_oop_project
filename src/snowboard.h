#pragma once

#include "equipment.h"

class Snowboard : public Equipment {
private:
    int length_;

    static int normalizeLength(int length);

public:
    static constexpr int DISCOUNT_DAYS = 7;
    static constexpr double DISCOUNT = 0.8;

    Snowboard(const std::string& id, const std::string& name, double pricePerDay, int length);

    int getLength() const;
    void setLength(int length);

    std::string getType() const override;
    double calculatePrice(int days) const override;
    int getSizeParameter() const override;
};
