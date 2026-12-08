/** \file VipTicket.h \brief VIP-билет */
#pragma once
#include "Ticket.h"

namespace cinema {

/** \brief VIP-билет с наценкой */
class VipTicket : public Ticket {
public:
    /** \param basePrice Базовая цена \param surcharge Наценка */
    VipTicket(double basePrice, double surcharge) : basePrice_(basePrice), surcharge_(surcharge) {}
    /** \return Цена с наценкой */
    double getPrice() const override { return basePrice_ + surcharge_; }
    /** \return Описание */
    std::string getDescription() const override { return "VIP ticket"; }

private:
    double basePrice_;
    double surcharge_;
};

} //namespace cinema