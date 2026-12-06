#include "repository.h"
#include "rental_error.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <utility>

Repository::Repository(const std::string& fileName, EquipmentFactory factory)
    : fileName_(fileName), factory_(std::move(factory)) {
    if (fileName_.empty()) {
        throw RentalError("File name must not be empty");
    }
}

const std::string& Repository::getFileName() const { return fileName_; }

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
               << std::quoted(client.getPhone()) << ' ' << std::quoted(client.getPassport()) << ' '
               << levelName(client.getLevel()) << '\n';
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

    output << "BOOKINGS " << service.getBookings().size() << '\n';
    for (const Booking& booking : service.getBookings()) {
        output << booking.getNumber() << ' ' << std::quoted(booking.getClientId()) << ' '
               << std::quoted(booking.getEquipmentId()) << ' ';
        writeDate(output, booking.getStartDate());
        output << ' ' << booking.getDays() << ' ' << statusName(booking.getStatus()) << '\n';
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
        service.addEquipment(factory_.create(type, id, name, pricePerDay, size));
    }

    const std::size_t clientCount = readHeader(input, "CLIENTS");
    for (std::size_t index = 0; index < clientCount; ++index) {
        std::string id;
        std::string fullName;
        std::string phone;
        std::string passport;
        std::string level;
        if (!(input >> std::quoted(id) >> std::quoted(fullName) >> std::quoted(phone)
                    >> std::quoted(passport) >> level)) {
            throw RentalError("Wrong client record in file");
        }
        try {
            service.addClient(Client(id, fullName, phone, passport, levelFromName(level)));
        } catch (const std::invalid_argument& error) {
            throw RentalError(std::string("Wrong client record in file: ") + error.what());
        }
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

    const std::size_t bookingCount = readHeader(input, "BOOKINGS");
    for (std::size_t index = 0; index < bookingCount; ++index) {
        std::size_t number = 0;
        std::string clientId;
        std::string equipmentId;
        if (!(input >> number >> std::quoted(clientId) >> std::quoted(equipmentId))) {
            throw RentalError("Wrong booking record in file");
        }
        const Date startDate = readDate(input);
        int days = 0;
        std::string status;
        if (!(input >> days >> status)) {
            throw RentalError("Wrong booking record in file");
        }
        BookingStatus bookingStatus = BookingStatus::Active;
        if (status == "issued") {
            bookingStatus = BookingStatus::Issued;
        } else if (status == "cancelled") {
            bookingStatus = BookingStatus::Cancelled;
        } else if (status != "active") {
            throw RentalError("Wrong booking status in file: " + status);
        }
        service.restoreBooking(Booking(number, clientId, equipmentId, startDate, days, bookingStatus));
    }
}
