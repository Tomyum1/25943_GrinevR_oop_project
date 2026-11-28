#pragma once

#include <string>

class Equipment {
private:
    std::string id_;
    std::string name_;
    std::string type_;
    double pricePerDay_;
    bool available_;

    static std::string normalizeId(const std::string& id);
    static std::string normalizeName(const std::string& name);
    static std::string normalizeType(const std::string& type);
    static double normalizePrice(double pricePerDay);
    void normalize();

public:
    Equipment();
    Equipment(const std::string& id, const std::string& name,
              const std::string& type, double pricePerDay);

    const std::string& getId() const;
    const std::string& getName() const;
    const std::string& getType() const;
    double getPricePerDay() const;
    bool isAvailable() const;

    void setName(const std::string& name);
    void setType(const std::string& type);
    void setPricePerDay(double pricePerDay);
    void setAvailable(bool available);

    double calculatePrice(int days) const;
    void print() const;
};
