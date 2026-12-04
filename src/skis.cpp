#include "skis.h"

#include <algorithm>

int Skis::normalizeLength(int length) {
    return std::clamp(length, 100, 210);
}

Skis::Skis(const std::string& id, const std::string& name, double pricePerDay, int length)
    : Equipment(id, name, pricePerDay), length_(normalizeLength(length)) {
}

int Skis::getLength() const { return length_; }
void Skis::setLength(int length) { length_ = normalizeLength(length); }

std::string Skis::getType() const { return "skis"; }

double Skis::calculatePrice(int days) const {
    return priceWithDiscount(days, DISCOUNT_DAYS, DISCOUNT);
}

int Skis::getSizeParameter() const {
    return getLength();
}
