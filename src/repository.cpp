#include "repository.h"
#include "bicycle.h"
#include "rental_error.h"
#include "skates.h"
#include "skis.h"
#include "snowboard.h"

#include <fstream>
#include <iomanip>

Repository::Repository(const std::string& fileName) : fileName_(fileName) {
    if (fileName_.empty()) {
        throw RentalError("File name must not be empty");
    }
}

const std::string& Repository::getFileName() const { return fileName_; }

std::unique_ptr<Equipment> Repository::createEquipment(const std::string& type, const std::string& id,
                                                       const std::string& name, double pricePerDay,
                                                       int size) {
    if (type == "bicycle") {
        return std::make_unique<Bicycle>(id, name, pricePerDay, size);
    }
    if (type == "skis") {
        return std::make_unique<Skis>(id, name, pricePerDay, size);
    }
    if (type == "snowboard") {
        return std::make_unique<Snowboard>(id, name, pricePerDay, size);
    }
    if (type == "skates") {
        return std::make_unique<Skates>(id, name, pricePerDay, size);
    }
    throw RentalError("Unknown equipment type: " + type);
}

void Repository::writeDate(std::ostream& output, const Date& date) {
    output << date.getDay() << ' ' << date.getMonth() << ' ' << date.getYear();
}

Date Repository::readDate(std::istream& input) {
    int day = 0;
    int month = 0;
    int year = 0;
    if (!(input >> day >> month >> year)) {
        throw RentalError("Wrong date in file");
    }
    return Date(day, month, year);
}

std::size_t Repository::readHeader(std::istream& input, const std::string& section) {
    std::string name;
    std::size_t count = 0;
    if (!(input >> name >> count) || name != section) {
        throw RentalError("Section " + section + " not found in file");
    }
    return count;
}

void Repository::save(const RentalService& service) const {
    std::ofstream output(fileName_);
    if (!output) {
        throw RentalError("Cannot open file " + fileName_ + " for writing");
    }
    output << std::setprecision(10);

    output << "EQUIPMENT " << service.getInventory().size() << '\n';
    for (const auto& item : service.getInventory()) {
        output << item->getType() << ' ' << std::quoted(item->getId()) << ' '
               << std::quoted(item->getName()) << ' ' << item->getPricePerDay() << ' '
               << item->getSizeParameter() << '\n';
    }

    output << "CLIENTS " << service.getClients().size() << '\n';
    for (const Client& client : service.getClients()) {
        output << std::quoted(client.getId()) << ' ' << std::quoted(client.getFullName()) << ' '
               << std::quoted(client.getPhone()) << ' ' << std::quoted(client.getPassport()) << '\n';
    }

    output << "CONTRACTS " << service.getContracts().size() << '\n';
    for (const RentalContract& contract : service.getContracts()) {
        output << contract.getNumber() << ' ' << std::quoted(contract.getClientId()) << ' '
               << std::quoted(contract.getEquipmentId()) << ' ';
        writeDate(output, contract.getStartDate());
        output << ' ' << contract.getDays() << ' ' << contract.getPrice() << ' '
               << (contract.isClosed() ? 1 : 0);
        if (contract.isClosed()) {
            output << ' ';
            writeDate(output, contract.getReturnDate());
            output << ' ' << contract.getFine();
        }
        output << '\n';
    }

    if (!output) {
        throw RentalError("Cannot write file " + fileName_);
    }
}

void Repository::load(RentalService& service) const {
    if (!service.isEmpty()) {
        throw RentalError("Data can be loaded only into an empty service");
    }
    std::ifstream input(fileName_);
    if (!input) {
        throw RentalError("Cannot open file " + fileName_);
    }

    const std::size_t equipmentCount = readHeader(input, "EQUIPMENT");
    for (std::size_t index = 0; index < equipmentCount; ++index) {
        std::string type;
        std::string id;
        std::string name;
        double pricePerDay = 0.0;
        int size = 0;
        if (!(input >> type >> std::quoted(id) >> std::quoted(name) >> pricePerDay >> size)) {
            throw RentalError("Wrong equipment record in file");
        }
        service.addEquipment(createEquipment(type, id, name, pricePerDay, size));
    }

    const std::size_t clientCount = readHeader(input, "CLIENTS");
    for (std::size_t index = 0; index < clientCount; ++index) {
        std::string id;
        std::string fullName;
        std::string phone;
        std::string passport;
        if (!(input >> std::quoted(id) >> std::quoted(fullName) >> std::quoted(phone)
                    >> std::quoted(passport))) {
            throw RentalError("Wrong client record in file");
        }
        service.addClient(Client(id, fullName, phone, passport));
    }

    const std::size_t contractCount = readHeader(input, "CONTRACTS");
    for (std::size_t index = 0; index < contractCount; ++index) {
        std::size_t number = 0;
        std::string clientId;
        std::string equipmentId;
        if (!(input >> number >> std::quoted(clientId) >> std::quoted(equipmentId))) {
            throw RentalError("Wrong contract record in file");
        }
        const Date startDate = readDate(input);
        int days = 0;
        double price = 0.0;
        int closed = 0;
        if (!(input >> days >> price >> closed)) {
            throw RentalError("Wrong contract record in file");
        }
        RentalContract contract(number, clientId, equipmentId, startDate, days, price);
        if (closed == 1) {
            const Date returnDate = readDate(input);
            double fine = 0.0;
            if (!(input >> fine)) {
                throw RentalError("Wrong contract record in file");
            }
            contract.close(returnDate, fine);
        }
        service.restoreContract(contract);
    }
}
