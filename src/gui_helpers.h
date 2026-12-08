#pragma once

#include "client.h"
#include "date.h"

#include <QDate>
#include <QString>

#include <string>

inline QDate toQDate(const Date& date) {
    return QDate(date.getYear(), date.getMonth(), date.getDay());
}

inline Date fromQDate(const QDate& date) {
    return Date(date.day(), date.month(), date.year());
}

inline QString toQString(const std::string& text) {
    return QString::fromStdString(text);
}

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

inline QString sizeTitle(const std::string& type, int size) {
    if (type == "bicycle") {
        return QString("рама %1\"").arg(size);
    }
    if (type == "skates") {
        return QString("размер %1").arg(size);
    }
    return QString("%1 см").arg(size);
}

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

inline QString money(double value) {
    return QString("%1 ₽").arg(value, 0, 'f', 2);
}
