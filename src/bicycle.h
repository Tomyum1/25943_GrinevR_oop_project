#pragma once

#include "equipment.h"

class Bicycle : public Equipment {
private:
    int frameSize_;

    static int normalizeFrameSize(int frameSize);

public:
    static constexpr int DISCOUNT_DAYS = 3;
    static constexpr double DISCOUNT = 0.9;

    Bicycle(const std::string& id, const std::string& name, double pricePerDay, int frameSize);

    int getFrameSize() const;
    void setFrameSize(int frameSize);

    std::string getType() const override;
    double calculatePrice(int days) const override;
    int getSizeParameter() const override;
};
