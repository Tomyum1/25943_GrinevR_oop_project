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

std::string Equipment::normalizeType(const std::string& type) {
    if (type == "bicycle" || type == "skis" || type == "snowboard" || type == "skates") {
        return type;
    }
    return "other";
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
    type_ = normalizeType(type_);
    pricePerDay_ = normalizePrice(pricePerDay_);
}

Equipment::Equipment()
    : id_("DEFAULT-ID"), name_("Unnamed equipment"), type_("other"),
      pricePerDay_(0.0), available_(true) {
}

Equipment::Equipment(const std::string& id, const std::string& name,
                     const std::string& type, double pricePerDay)
    : id_(id), name_(name), type_(type), pricePerDay_(pricePerDay), available_(true) {
    normalize();
}

const std::string& Equipment::getId() const { return id_; }
const std::string& Equipment::getName() const { return name_; }
const std::string& Equipment::getType() const { return type_; }
double Equipment::getPricePerDay() const { return pricePerDay_; }
bool Equipment::isAvailable() const { return available_; }

void Equipment::setName(const std::string& name) { name_ = normalizeName(name); }
void Equipment::setType(const std::string& type) { type_ = normalizeType(type); }
void Equipment::setPricePerDay(double pricePerDay) { pricePerDay_ = normalizePrice(pricePerDay); }
void Equipment::setAvailable(bool available) { available_ = available; }

double Equipment::calculatePrice(int days) const {
    if (days <= 0) {
        throw std::invalid_argument("Rental period must be positive");
    }

    double price = pricePerDay_ * days;
    if (type_ == "bicycle" && days >= 3) {
        price *= 0.9;
    } else if ((type_ == "skis" || type_ == "snowboard") && days >= 7) {
        price *= 0.8;
    } else if (type_ == "skates" && days >= 5) {
        price *= 0.85;
    }
    return price;
}

void Equipment::print() const {
    std::cout << "---------- EQUIPMENT ----------\n";
    std::cout << "ID: " << id_ << "\nName: " << name_ << "\nType: " << type_ << '\n';
    std::cout << "Price per day: " << pricePerDay_ << '\n';
    std::cout << "Available: " << (available_ ? "yes" : "no") << '\n';
    std::cout << "-------------------------------\n";
}
