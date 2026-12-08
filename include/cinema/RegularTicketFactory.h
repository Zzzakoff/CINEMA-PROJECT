/** \file RegularTicketFactory.h \brief Фабрика обычных билетов */
#pragma once
#include "TicketFactory.h"
#include "RegularTicket.h"

namespace cinema {

/** \brief Создаёт обычные билеты */
class RegularTicketFactory : public TicketFactory {
public:
    /** \param basePrice Базовая цена \return RegularTicket* */
    Ticket* createTicket(double basePrice) const override { return new RegularTicket(basePrice); }
};

} //namespace cinema