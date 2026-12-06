#include "price_calculator.h"

#include <cmath>
#include <stdexcept>
#include <utility>

double BasePrice::calculate(const Equipment& equipment, const Client&, const Date&, int days) const {
    return equipment.calculatePrice(days);
}

std::string BasePrice::describe() const { return "base price"; }

PriceDecorator::PriceDecorator(std::unique_ptr<PriceCalculator> inner) : inner_(std::move(inner)) {
    if (inner_ == nullptr) {
        throw std::invalid_argument("Price decorator needs an inner calculator");
    }
}

const PriceCalculator& PriceDecorator::inner() const { return *inner_; }

SeasonalPrice::SeasonalPrice(std::unique_ptr<PriceCalculator> inner, double highFactor, double lowFactor)
    : PriceDecorator(std::move(inner)), highFactor_(highFactor), lowFactor_(lowFactor) {
    if (!std::isfinite(highFactor_) || !std::isfinite(lowFactor_) || highFactor_ <= 0.0 || lowFactor_ <= 0.0) {
        throw std::invalid_argument("Season factors must be positive");
    }
}

bool SeasonalPrice::isHighSeason(const std::string& type, int month) {
    if (type == "bicycle") {
        return month >= 6 && month <= 8;
    }
    return month == 12 || month <= 2;
}

bool SeasonalPrice::isLowSeason(const std::string& type, int month) {
    if (type == "bicycle") {
        return month >= 11 || month <= 3;
    }
    return month >= 5 && month <= 9;
}

double SeasonalPrice::factor(const std::string& type, int month) const {
    if (isHighSeason(type, month)) {
        return highFactor_;
    }
    if (isLowSeason(type, month)) {
        return lowFactor_;
    }
    return 1.0;
}

double SeasonalPrice::calculate(const Equipment& equipment, const Client& client,
                                const Date& startDate, int days) const {
    return inner().calculate(equipment, client, startDate, days) *
           factor(equipment.getType(), startDate.getMonth());
}

std::string SeasonalPrice::describe() const { return inner().describe() + " + season"; }

ClientLevelDiscount::ClientLevelDiscount(std::unique_ptr<PriceCalculator> inner)
    : PriceDecorator(std::move(inner)) {
}

double ClientLevelDiscount::discount(ClientLevel level) {
    switch (level) {
    case ClientLevel::Loyal:
        return 0.05;
    case ClientLevel::Vip:
        return 0.15;
    case ClientLevel::Regular:
        break;
    }
    return 0.0;
}

double ClientLevelDiscount::calculate(const Equipment& equipment, const Client& client,
                                      const Date& startDate, int days) const {
    return inner().calculate(equipment, client, startDate, days) * (1.0 - discount(client.getLevel()));
}

std::string ClientLevelDiscount::describe() const { return inner().describe() + " + client level"; }
