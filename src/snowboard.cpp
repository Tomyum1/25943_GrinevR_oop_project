#include "snowboard.h"

#include <algorithm>

int Snowboard::normalizeLength(int length) {
    return std::clamp(length, 90, 180);
}

Snowboard::Snowboard(const std::string& id, const std::string& name, double pricePerDay, int length)
    : Equipment(id, name, pricePerDay), length_(normalizeLength(length)) {
}

int Snowboard::getLength() const { return length_; }
void Snowboard::setLength(int length) { length_ = normalizeLength(length); }

std::string Snowboard::getType() const { return "snowboard"; }

double Snowboard::calculatePrice(int days) const {
    return priceWithDiscount(days, DISCOUNT_DAYS, DISCOUNT);
}

int Snowboard::getSizeParameter() const {
    return getLength();
}
