#include "client.h"

#include <cctype>
#include <ostream>
#include <stdexcept>

static std::string onlyDigits(const std::string& text) {
    std::string digits;
    for (char symbol : text) {
        if (std::isdigit(static_cast<unsigned char>(symbol))) {
            digits += symbol;
        }
    }
    return digits;
}

std::string Client::normalizeId(const std::string& id) {
    return id.empty() ? "UNKNOWN-ID" : id;
}

std::string Client::normalizeFullName(const std::string& fullName) {
    if (fullName.empty()) {
        throw std::invalid_argument("Client name must not be empty");
    }
    return fullName;
}

std::string Client::normalizePhone(const std::string& phone) {
    std::string digits = onlyDigits(phone);
    if (digits.size() == 11 && digits[0] == '8') {
        digits[0] = '7';
    }
    if (digits.size() != 11 || digits[0] != '7') {
        throw std::invalid_argument("Phone must contain 11 digits");
    }
    return "+" + digits;
}

std::string Client::normalizePassport(const std::string& passport) {
    const std::string digits = onlyDigits(passport);
    if (digits.size() != 10) {
        throw std::invalid_argument("Passport must contain 10 digits");
    }
    return digits.substr(0, 4) + " " + digits.substr(4);
}

void Client::normalize() {
    id_ = normalizeId(id_);
    fullName_ = normalizeFullName(fullName_);
    phone_ = normalizePhone(phone_);
    passport_ = normalizePassport(passport_);
}

Client::Client(const std::string& id, const std::string& fullName,
               const std::string& phone, const std::string& passport, ClientLevel level)
    : id_(id), fullName_(fullName), phone_(phone), passport_(passport), level_(level) {
    normalize();
}

const std::string& Client::getId() const { return id_; }
const std::string& Client::getFullName() const { return fullName_; }
const std::string& Client::getPhone() const { return phone_; }
const std::string& Client::getPassport() const { return passport_; }
ClientLevel Client::getLevel() const { return level_; }

void Client::setFullName(const std::string& fullName) { fullName_ = normalizeFullName(fullName); }
void Client::setPhone(const std::string& phone) { phone_ = normalizePhone(phone); }
void Client::setLevel(ClientLevel level) { level_ = level; }

std::string levelName(ClientLevel level) {
    switch (level) {
    case ClientLevel::Loyal:
        return "loyal";
    case ClientLevel::Vip:
        return "vip";
    case ClientLevel::Regular:
        break;
    }
    return "regular";
}

ClientLevel levelFromName(const std::string& name) {
    if (name == "regular") {
        return ClientLevel::Regular;
    }
    if (name == "loyal") {
        return ClientLevel::Loyal;
    }
    if (name == "vip") {
        return ClientLevel::Vip;
    }
    throw std::invalid_argument("Unknown client level: " + name);
}

std::ostream& operator<<(std::ostream& output, const Client& client) {
    output << "---------- CLIENT ----------\n";
    output << "ID: " << client.getId() << "\nName: " << client.getFullName() << '\n';
    output << "Phone: " << client.getPhone() << "\nPassport: " << client.getPassport() << '\n';
    output << "Level: " << levelName(client.getLevel()) << '\n';
    output << "----------------------------\n";
    return output;
}
