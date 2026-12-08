/** \file Ticket.h \brief Абстрактный билет */
#pragma once
#include <string>

namespace cinema {

/** \brief Абстрактный билет */
class Ticket {
public:
    /** \brief Виртуальный деструктор */
    virtual ~Ticket() {}
    /** \return Цена билета */
    virtual double getPrice() const = 0;
    /** \return Описание билета */
    virtual std::string getDescription() const = 0;
};

} //namespace cinema