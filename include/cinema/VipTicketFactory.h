/** \file VipTicketFactory.h \brief Фабрика VIP-билетов */
#pragma once
#include "TicketFactory.h"
#include "VipTicket.h"

namespace cinema {

/** \brief Создаёт VIP-билеты с наценкой 50% */
class VipTicketFactory : public TicketFactory {
public:
    /** \param basePrice Базовая цена \return VipTicket* */
    Ticket* createTicket(double basePrice) const override { return new VipTicket(basePrice, basePrice * 0.5); }
};

} //namespace cinema