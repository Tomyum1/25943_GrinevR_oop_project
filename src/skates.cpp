#include "skates.h"

#include <algorithm>

int Skates::normalizeBootSize(int bootSize) {
    return std::clamp(bootSize, 28, 48);
}

Skates::Skates(const std::string& id, const std::string& name, double pricePerDay, int bootSize)
    : Equipment(id, name, pricePerDay), bootSize_(normalizeBootSize(bootSize)) {
}

int Skates::getBootSize() const { return bootSize_; }
void Skates::setBootSize(int bootSize) { bootSize_ = normalizeBootSize(bootSize); }

std::string Skates::getType() const { return "skates"; }

double Skates::calculatePrice(int days) const {
    return priceWithDiscount(days, DISCOUNT_DAYS, DISCOUNT);
}

int Skates::getSizeParameter() const {
    return getBootSize();
}
