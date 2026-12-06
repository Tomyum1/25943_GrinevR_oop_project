#pragma once

#include "equipment_factory.h"
#include "rental_service.h"

#include <istream>
#include <memory>
#include <ostream>
#include <string>

class Repository {
private:
    std::string fileName_;
    EquipmentFactory factory_;

    static void writeDate(std::ostream& output, const Date& date);
    static Date readDate(std::istream& input);
    static std::size_t readHeader(std::istream& input, const std::string& section);

public:
    explicit Repository(const std::string& fileName,
                        EquipmentFactory factory = EquipmentFactory::createDefault());

    const std::string& getFileName() const;

    void save(const RentalService& service) const;
    void load(RentalService& service) const;
};
