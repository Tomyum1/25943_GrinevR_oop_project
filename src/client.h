#pragma once

/// @file client.h
/// @brief Rental client.

#include <ostream>
#include <string>

/// @brief Client level that gives a discount.
enum class ClientLevel {
    Regular,
    Loyal,
    Vip
};

/// @brief Client of the rental shop.
/// Phone and passport are checked and normalized in the constructor.
class Client {
private:
    std::string id_;
    std::string fullName_;
    std::string phone_;
    std::string passport_;
    ClientLevel level_;

    static std::string normalizeId(const std::string& id);
    static std::string normalizeFullName(const std::string& fullName);
    static std::string normalizePhone(const std::string& phone);
    static std::string normalizePassport(const std::string& passport);
    void normalize();

public:
    /// @brief Creates a client.
    /// @param id Client number, for example CL-001.
    /// @param fullName Full name.
    /// @param phone Phone with 11 digits, starting with 7 or 8.
    /// @param passport Passport with 10 digits.
    /// @param level Client level.
    /// @throws std::invalid_argument if the data is wrong.
    Client(const std::string& id, const std::string& fullName,
           const std::string& phone, const std::string& passport,
           ClientLevel level = ClientLevel::Regular);

    /// @return Client number.
    const std::string& getId() const;
    /// @return Full name.
    const std::string& getFullName() const;
    /// @return Phone in the form +7XXXXXXXXXX.
    const std::string& getPhone() const;
    /// @return Passport in the form XXXX XXXXXX.
    const std::string& getPassport() const;
    /// @return Client level.
    ClientLevel getLevel() const;

    /// @brief Changes the full name.
    void setFullName(const std::string& fullName);
    /// @brief Changes the phone.
    void setPhone(const std::string& phone);
    /// @brief Changes the client level.
    void setLevel(ClientLevel level);
};

/// @brief Converts a level to the name used in files.
std::string levelName(ClientLevel level);
/// @brief Converts a name from a file to a level.
/// @throws std::invalid_argument for an unknown name.
ClientLevel levelFromName(const std::string& name);

/// @brief Prints a client to a stream.
std::ostream& operator<<(std::ostream& output, const Client& client);
