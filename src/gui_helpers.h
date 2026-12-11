#pragma once

/// @file gui_helpers.h
/// @brief Small helper functions for the Qt interface.

#include "client.h"
#include "date.h"

#include <QDate>
#include <QString>

#include <string>

/// @brief Converts Date to QDate.
inline QDate toQDate(const Date& date) {
    return QDate(date.getYear(), date.getMonth(), date.getDay());
}

/// @brief Converts QDate to Date.
inline Date fromQDate(const QDate& date) {
    return Date(date.day(), date.month(), date.year());
}

/// @brief Converts std::string to QString.
inline QString toQString(const std::string& text) {
    return QString::fromStdString(text);
}

/// @return Russian title of the equipment type.
inline QString typeTitle(const std::string& type) {
    if (type == "bicycle") {
        return "Велосипед";
    }
    if (type == "skis") {
        return "Лыжи";
    }
    if (type == "snowboard") {
        return "Сноуборд";
    }
    if (type == "skates") {
        return "Коньки";
    }
    return toQString(type);
}

/// @return Size with units for the equipment type.
inline QString sizeTitle(const std::string& type, int size) {
    if (type == "bicycle") {
        return QString("рама %1\"").arg(size);
    }
    if (type == "skates") {
        return QString("размер %1").arg(size);
    }
    return QString("%1 см").arg(size);
}

/// @return Russian title of the client level.
inline QString levelTitle(ClientLevel level) {
    switch (level) {
    case ClientLevel::Loyal:
        return "Постоянный";
    case ClientLevel::Vip:
        return "VIP";
    case ClientLevel::Regular:
        break;
    }
    return "Обычный";
}

/// @return Sum of money with two digits and the ruble sign.
inline QString money(double value) {
    return QString("%1 ₽").arg(value, 0, 'f', 2);
}
