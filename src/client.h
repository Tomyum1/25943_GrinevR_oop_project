#pragma once

#include <ostream>
#include <string>

enum class ClientLevel {
    Regular,
    Loyal,
    Vip
};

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
    Client(const std::string& id, const std::string& fullName,
           const std::string& phone, const std::string& passport,
           ClientLevel level = ClientLevel::Regular);

    const std::string& getId() const;
    const std::string& getFullName() const;
    const std::string& getPhone() const;
    const std::string& getPassport() const;
    ClientLevel getLevel() const;

    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setLevel(ClientLevel level);
};

std::string levelName(ClientLevel level);
ClientLevel levelFromName(const std::string& name);

std::ostream& operator<<(std::ostream& output, const Client& client);
