#pragma once

/// @file rental_error.h
/// @brief Exception of the rental logic.

#include <stdexcept>
#include <string>

/// @brief Error of the rental logic, for example a rented item or a wrong id.
class RentalError : public std::runtime_error {
public:
    /// @brief Creates an error with a message.
    explicit RentalError(const std::string& message)
        : std::runtime_error(message) {}
};
