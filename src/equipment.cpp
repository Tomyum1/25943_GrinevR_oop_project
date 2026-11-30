#include "equipment.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

std::string Equipment::normalizeId(const std::string& id) {
    return id.empty() ? "UNKNOWN-ID" : id;
}

std::string Equipment::normalizeName(const std::string& name) {
    return name.empty() ? "Unnamed equipment" : name;
}

double Equipment::normalizePrice(double pricePerDay) {
    if (!std::isfinite(pricePerDay) || pricePerDay < 0.0) {
        throw std::invalid_argument("Price per day must be non-negative");
    }
    return pricePerDay;
}

void Equipment::normalize() {
    id_ = normalizeId(id_);
    name_ = normalizeName(name_);
    pricePerDay_ = normalizePrice(pricePerDay_);
}

Equipment::Equipment(const std::string& id, const std::string& name, double pricePerDay)
    : id_(id), name_(name), pricePerDay_(pricePerDay), available_(true) {
    normalize();
}

const std::string& Equipment::getId() const { return id_; }
const std::string& Equipment::getName() const { return name_; }
double Equipment::getPricePerDay() const { return pricePerDay_; }
bool Equipment::isAvailable() const { return available_; }

void Equipment::setName(const std::string& name) { name_ = normalizeName(name); }
void Equipment::setPricePerDay(double pricePerDay) { pricePerDay_ = normalizePrice(pricePerDay); }
void Equipment::setAvailable(bool available) { available_ = available; }

double Equipment::basePrice(int days) const {
    if (days <= 0) {
        throw std::invalid_argument("Rental period must be positive");
    }
    return pricePerDay_ * days;
}

double Equipment::priceWithDiscount(int days, int discountDays, double discount) const {
    const double price = basePrice(days);
    return days >= discountDays ? price * discount : price;
}

void Equipment::print() const {
    std::cout << "---------- EQUIPMENT ----------\n";
    std::cout << "ID: " << id_ << "\nName: " << name_ << "\nType: " << getType() << '\n';
    std::cout << "Price per day: " << pricePerDay_ << '\n';
    std::cout << "Available: " << (available_ ? "yes" : "no") << '\n';
    std::cout << "-------------------------------\n";
}
