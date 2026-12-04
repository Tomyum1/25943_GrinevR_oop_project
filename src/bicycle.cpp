#include "bicycle.h"

#include <algorithm>

int Bicycle::normalizeFrameSize(int frameSize) {
    return std::clamp(frameSize, 10, 26);
}

Bicycle::Bicycle(const std::string& id, const std::string& name, double pricePerDay, int frameSize)
    : Equipment(id, name, pricePerDay), frameSize_(normalizeFrameSize(frameSize)) {
}

int Bicycle::getFrameSize() const { return frameSize_; }
void Bicycle::setFrameSize(int frameSize) { frameSize_ = normalizeFrameSize(frameSize); }

std::string Bicycle::getType() const { return "bicycle"; }

double Bicycle::calculatePrice(int days) const {
    return priceWithDiscount(days, DISCOUNT_DAYS, DISCOUNT);
}

int Bicycle::getSizeParameter() const {
    return getFrameSize();
}
