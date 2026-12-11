#pragma once

/// @file repository.h
/// @brief Saving and loading data to a text file.

#include "equipment_factory.h"
#include "rental_service.h"

#include <istream>
#include <ostream>
#include <string>

/// @brief Saves all service data to a text file and loads it back.
/// The file has four sections: EQUIPMENT, CLIENTS, CONTRACTS and BOOKINGS.
class Repository {
private:
    std::string fileName_;

    static void writeDate(std::ostream& output, const Date& date);
    static Date readDate(std::istream& input);
    static std::size_t readHeader(std::istream& input, const std::string& section);

public:
    /// @brief Creates a repository for the file.
    /// @throws RentalError if the file name is empty.
    explicit Repository(const std::string& fileName);

    /// @return File name.
    const std::string& getFileName() const;

    /// @brief Writes all data of the service to the file.
    /// @throws RentalError if the file cannot be written.
    void save(const RentalService& service) const;
    /// @brief Reads data from the file into an empty service.
    /// @throws RentalError if the file is missing or has wrong records.
    void load(RentalService& service) const;
};
