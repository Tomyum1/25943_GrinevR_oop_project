#pragma once

#include <ostream>
#include <string>

class Equipment {
    friend class RentalService;

private:
    std::string id_;
    std::string name_;
    double pricePerDay_;
    bool available_;

    static std::string normalizeId(const std::string& id);
    static std::string normalizeName(const std::string& name);
    static double normalizePrice(double pricePerDay);
    void normalize();
    double basePrice(int days) const;
    void setAvailable(bool available);

protected:
    double priceWithDiscount(int days, int discountDays, double discount) const;

public:
    Equipment(const std::string& id, const std::string& name, double pricePerDay);
    virtual ~Equipment() = default;

    const std::string& getId() const;
    const std::string& getName() const;
    double getPricePerDay() const;
    bool isAvailable() const;

    void setName(const std::string& name);
    void setPricePerDay(double pricePerDay);

    virtual std::string getType() const = 0;
    virtual double calculatePrice(int days) const = 0;
    virtual int getSizeParameter() const = 0;
};

std::ostream& operator<<(std::ostream& output, const Equipment& equipment);
