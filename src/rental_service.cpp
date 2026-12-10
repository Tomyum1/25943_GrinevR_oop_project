#include "rental_service.h"
#include "rental_error.h"

#include <stdexcept>
#include <utility>

RentalService::RentalService()
    : priceCalculator_(std::make_unique<BasePrice>()), nextContractNumber_(0), nextBookingNumber_(0) {
}

void RentalService::addEquipment(std::unique_ptr<Equipment> equipment) {
    if (equipment == nullptr) {
        throw RentalError("Equipment is empty");
    }
    for (const auto& item : inventory_) {
        if (item->getId() == equipment->getId()) {
            throw RentalError("Equipment " + equipment->getId() + " already exists");
        }
    }
    inventory_.push_back(std::move(equipment));
}

void RentalService::addClient(const Client& client) {
    for (const Client& item : clients_) {
        if (item.getId() == client.getId()) {
            throw RentalError("Client " + client.getId() + " already exists");
        }
        if (item.getPassport() == client.getPassport()) {
            throw RentalError("Client with passport " + client.getPassport() + " already exists");
        }
    }
    clients_.push_back(client);
}

void RentalService::addFinePolicy(std::unique_ptr<FinePolicy> policy) {
    if (policy == nullptr) {
        throw RentalError("Fine policy is empty");
    }
    finePolicies_.push_back(std::move(policy));
}

void RentalService::setPriceCalculator(std::unique_ptr<PriceCalculator> calculator) {
    if (calculator == nullptr) {
        throw RentalError("Price calculator is empty");
    }
    priceCalculator_ = std::move(calculator);
}

bool RentalService::isEquipmentUsed(const std::string& id) const {
    for (const RentalContract& contract : contracts_) {
        if (contract.getEquipmentId() == id) {
            return true;
        }
    }
    for (const Booking& booking : bookings_) {
        if (booking.getEquipmentId() == id) {
            return true;
        }
    }
    return false;
}

bool RentalService::isClientUsed(const std::string& id) const {
    for (const RentalContract& contract : contracts_) {
        if (contract.getClientId() == id) {
            return true;
        }
    }
    for (const Booking& booking : bookings_) {
        if (booking.getClientId() == id) {
            return true;
        }
    }
    return false;
}

void RentalService::updateEquipment(const std::string& id, const std::string& name, double pricePerDay) {
    Equipment& equipment = findEquipmentForChange(id);
    equipment.setPricePerDay(pricePerDay);
    equipment.setName(name);
}

void RentalService::removeEquipment(const std::string& id) {
    findEquipment(id);
    if (isEquipmentUsed(id)) {
        throw RentalError("Equipment " + id + " has contracts or bookings");
    }
    for (std::size_t index = 0; index < inventory_.size(); ++index) {
        if (inventory_[index]->getId() == id) {
            inventory_.erase(inventory_.begin() + index);
            return;
        }
    }
}

void RentalService::updateClient(const std::string& id, const std::string& fullName, const std::string& phone,
                                 ClientLevel level) {
    Client& client = findClientForChange(id);
    const Client checked(id, fullName, phone, client.getPassport(), level);
    client.setFullName(checked.getFullName());
    client.setPhone(checked.getPhone());
    client.setLevel(checked.getLevel());
}

void RentalService::removeClient(const std::string& id) {
    findClient(id);
    if (isClientUsed(id)) {
        throw RentalError("Client " + id + " has contracts or bookings");
    }
    for (std::size_t index = 0; index < clients_.size(); ++index) {
        if (clients_[index].getId() == id) {
            clients_.erase(clients_.begin() + index);
            return;
        }
    }
}

static std::string makeId(const std::string& prefix, int number) {
    std::string digits = std::to_string(number);
    while (digits.size() < 3) {
        digits = "0" + digits;
    }
    return prefix + "-" + digits;
}

bool RentalService::hasEquipment(const std::string& id) const {
    for (const auto& item : inventory_) {
        if (item->getId() == id) {
            return true;
        }
    }
    return false;
}

bool RentalService::hasClient(const std::string& id) const {
    for (const Client& client : clients_) {
        if (client.getId() == id) {
            return true;
        }
    }
    return false;
}

std::string RentalService::nextEquipmentId(const std::string& type) const {
    std::string prefix = "ITEM";
    if (type == "bicycle") {
        prefix = "BIKE";
    } else if (type == "skis") {
        prefix = "SKI";
    } else if (type == "snowboard") {
        prefix = "SNOW";
    } else if (type == "skates") {
        prefix = "SKATE";
    }

    int number = 1;
    for (const auto& item : inventory_) {
        if (item->getType() == type) {
            ++number;
        }
    }
    while (hasEquipment(makeId(prefix, number))) {
        ++number;
    }
    return makeId(prefix, number);
}

std::string RentalService::nextClientId() const {
    int number = static_cast<int>(clients_.size()) + 1;
    while (hasClient(makeId("CL", number))) {
        ++number;
    }
    return makeId("CL", number);
}

Equipment& RentalService::findEquipmentForChange(const std::string& id) {
    for (auto& item : inventory_) {
        if (item->getId() == id) {
            return *item;
        }
    }
    throw RentalError("Equipment " + id + " not found");
}

Client& RentalService::findClientForChange(const std::string& id) {
    for (Client& client : clients_) {
        if (client.getId() == id) {
            return client;
        }
    }
    throw RentalError("Client " + id + " not found");
}

const Equipment& RentalService::findEquipment(const std::string& id) const {
    for (const auto& item : inventory_) {
        if (item->getId() == id) {
            return *item;
        }
    }
    throw RentalError("Equipment " + id + " not found");
}

const Client& RentalService::findClient(const std::string& id) const {
    for (const Client& client : clients_) {
        if (client.getId() == id) {
            return client;
        }
    }
    throw RentalError("Client " + id + " not found");
}

RentalContract& RentalService::findContractForChange(std::size_t number) {
    for (RentalContract& contract : contracts_) {
        if (contract.getNumber() == number) {
            return contract;
        }
    }
    throw RentalError("Contract #" + std::to_string(number) + " not found");
}

const RentalContract& RentalService::findContract(std::size_t number) const {
    for (const RentalContract& contract : contracts_) {
        if (contract.getNumber() == number) {
            return contract;
        }
    }
    throw RentalError("Contract #" + std::to_string(number) + " not found");
}

Booking& RentalService::findBookingForChange(std::size_t number) {
    for (Booking& booking : bookings_) {
        if (booking.getNumber() == number) {
            return booking;
        }
    }
    throw RentalError("Booking #" + std::to_string(number) + " not found");
}

const Booking& RentalService::findBooking(std::size_t number) const {
    for (const Booking& booking : bookings_) {
        if (booking.getNumber() == number) {
            return booking;
        }
    }
    throw RentalError("Booking #" + std::to_string(number) + " not found");
}

double RentalService::quotePrice(const std::string& clientId, const std::string& equipmentId,
                                 const Date& startDate, int days) const {
    return priceCalculator_->calculate(findEquipment(equipmentId), findClient(clientId), startDate, days);
}

void RentalService::checkPeriodIsFree(const std::string& equipmentId, const Date& startDate, int days,
                                      std::size_t ignoredBooking) const {
    if (days <= 0) {
        throw std::invalid_argument("Rental period must be positive");
    }
    for (const RentalContract& contract : contracts_) {
        if (!contract.isClosed() && contract.getEquipmentId() == equipmentId &&
                Booking::intervalsOverlap(contract.getStartDate(), contract.getDays(), startDate, days)) {
            throw RentalError("Equipment " + equipmentId + " is rented in this period (contract #" +
                              std::to_string(contract.getNumber()) + ")");
        }
    }
    for (const Booking& booking : bookings_) {
        if (booking.getNumber() != ignoredBooking && booking.getEquipmentId() == equipmentId &&
                booking.overlaps(startDate, days)) {
            throw RentalError("Equipment " + equipmentId + " is booked in this period (booking #" +
                              std::to_string(booking.getNumber()) + ")");
        }
    }
}

bool RentalService::isFree(const std::string& equipmentId, const Date& startDate, int days) const {
    findEquipment(equipmentId);
    try {
        checkPeriodIsFree(equipmentId, startDate, days, 0);
        return true;
    } catch (const RentalError&) {
        return false;
    }
}

std::size_t RentalService::createContract(const std::string& clientId, const std::string& equipmentId,
                                          const Date& startDate, int days, std::size_t ignoredBooking) {
    findClient(clientId);
    Equipment& equipment = findEquipmentForChange(equipmentId);
    if (!equipment.isAvailable()) {
        throw RentalError("Equipment " + equipmentId + " is already rented");
    }
    checkPeriodIsFree(equipmentId, startDate, days, ignoredBooking);

    const double price = quotePrice(clientId, equipmentId, startDate, days);
    contracts_.emplace_back(nextContractNumber_ + 1, clientId, equipmentId, startDate, days, price);
    ++nextContractNumber_;
    equipment.setAvailable(false);
    return nextContractNumber_;
}

std::size_t RentalService::rentEquipment(const std::string& clientId, const std::string& equipmentId,
                                         const Date& startDate, int days) {
    return createContract(clientId, equipmentId, startDate, days, 0);
}

double RentalService::calculateFine(std::size_t number, const Date& returnDate, Damage damage) const {
    const RentalContract& contract = findContract(number);
    const Equipment& equipment = findEquipment(contract.getEquipmentId());

    double fine = 0.0;
    for (const auto& policy : finePolicies_) {
        fine += policy->calculate(contract, equipment, returnDate, damage);
    }
    return fine;
}

double RentalService::returnEquipment(std::size_t number, const Date& returnDate, Damage damage) {
    RentalContract& contract = findContractForChange(number);
    if (contract.isClosed()) {
        throw RentalError("Contract #" + std::to_string(number) + " is already closed");
    }
    Equipment& equipment = findEquipmentForChange(contract.getEquipmentId());

    const double fine = calculateFine(number, returnDate, damage);
    contract.close(returnDate, fine);
    equipment.setAvailable(true);
    return fine;
}

void RentalService::restoreContract(const RentalContract& contract) {
    findClient(contract.getClientId());
    Equipment& equipment = findEquipmentForChange(contract.getEquipmentId());
    for (const RentalContract& item : contracts_) {
        if (item.getNumber() == contract.getNumber()) {
            throw RentalError("Contract #" + std::to_string(contract.getNumber()) + " already exists");
        }
    }
    if (!contract.isClosed()) {
        if (!equipment.isAvailable()) {
            throw RentalError("Equipment " + equipment.getId() + " is in two open contracts");
        }
        equipment.setAvailable(false);
    }
    contracts_.push_back(contract);
    if (contract.getNumber() > nextContractNumber_) {
        nextContractNumber_ = contract.getNumber();
    }
}

std::size_t RentalService::bookEquipment(const std::string& clientId, const std::string& equipmentId,
                                         const Date& startDate, int days) {
    findClient(clientId);
    findEquipment(equipmentId);
    checkPeriodIsFree(equipmentId, startDate, days, 0);
    bookings_.emplace_back(nextBookingNumber_ + 1, clientId, equipmentId, startDate, days);
    ++nextBookingNumber_;
    return nextBookingNumber_;
}

void RentalService::cancelBooking(std::size_t number) {
    Booking& booking = findBookingForChange(number);
    if (!booking.isActive()) {
        throw RentalError("Booking #" + std::to_string(number) + " is not active");
    }
    booking.cancel();
}

std::size_t RentalService::issueBooking(std::size_t number) {
    Booking& booking = findBookingForChange(number);
    if (!booking.isActive()) {
        throw RentalError("Booking #" + std::to_string(number) + " is not active");
    }
    const std::size_t contract = createContract(booking.getClientId(), booking.getEquipmentId(),
                                                booking.getStartDate(), booking.getDays(), number);
    booking.markIssued();
    return contract;
}

void RentalService::restoreBooking(const Booking& booking) {
    findClient(booking.getClientId());
    findEquipment(booking.getEquipmentId());
    for (const Booking& item : bookings_) {
        if (item.getNumber() == booking.getNumber()) {
            throw RentalError("Booking #" + std::to_string(booking.getNumber()) + " already exists");
        }
    }
    bookings_.push_back(booking);
    if (booking.getNumber() > nextBookingNumber_) {
        nextBookingNumber_ = booking.getNumber();
    }
}

std::vector<std::size_t> RentalService::overdueContracts(const Date& today) const {
    std::vector<std::size_t> numbers;
    for (const RentalContract& contract : contracts_) {
        if (contract.isOverdue(today)) {
            numbers.push_back(contract.getNumber());
        }
    }
    return numbers;
}

std::vector<std::size_t> RentalService::clientContracts(const std::string& clientId) const {
    std::vector<std::size_t> numbers;
    for (const RentalContract& contract : contracts_) {
        if (contract.getClientId() == clientId) {
            numbers.push_back(contract.getNumber());
        }
    }
    return numbers;
}

double RentalService::totalIncome() const {
    double income = 0.0;
    for (const RentalContract& contract : contracts_) {
        income += contract.getTotal();
    }
    return income;
}

bool RentalService::isEmpty() const {
    return inventory_.empty() && clients_.empty() && contracts_.empty() && bookings_.empty();
}

const std::vector<std::unique_ptr<Equipment>>& RentalService::getInventory() const { return inventory_; }
const std::vector<Client>& RentalService::getClients() const { return clients_; }
const std::vector<RentalContract>& RentalService::getContracts() const { return contracts_; }
const std::vector<Booking>& RentalService::getBookings() const { return bookings_; }
const PriceCalculator& RentalService::getPriceCalculator() const { return *priceCalculator_; }

const std::vector<std::unique_ptr<FinePolicy>>& RentalService::getFinePolicies() const {
    return finePolicies_;
}
