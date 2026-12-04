#pragma once

#include "equipment.h"
#include "rental_service.h"

#include <istream>
#include <memory>
#include <ostream>
#include <string>

class Repository {
private:
    std::string fileName_;

    static std::unique_ptr<Equipment> createEquipment(const std::string& type, const std::string& id,
                                                      const std::string& name, double pricePerDay,
                                                      int size);
    static void writeDate(std::ostream& output, const Date& date);
    static Date readDate(std::istream& input);
    static std::size_t readHeader(std::istream& input, const std::string& section);

public:
    explicit Repository(const std::string& fileName);

    const std::string& getFileName() const;

    void save(const RentalService& service) const;
    void load(RentalService& service) const;
};
