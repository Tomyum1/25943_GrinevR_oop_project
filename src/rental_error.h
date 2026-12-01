#pragma once

#include <stdexcept>
#include <string>

class RentalError : public std::runtime_error {
public:
    explicit RentalError(const std::string& message)
        : std::runtime_error(message) {}
};
