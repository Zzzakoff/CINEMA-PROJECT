/** \file RegularTicket.h \brief Обычный билет */
#pragma once
#include "Ticket.h"

namespace cinema {

/** \brief Обычный билет */
class RegularTicket : public Ticket {
public:
    /** \param basePrice Базовая цена */
    explicit RegularTicket(double basePrice) : basePrice_(basePrice) {}
    /** \return Базовая цена */
    double getPrice() const override { return basePrice_; }
    /** \return Описание */
    std::string getDescription() const override { return "Regular ticket"; }

private:
    double basePrice_;
};

} //namespace cinema