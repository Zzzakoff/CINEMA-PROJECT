/** \file TicketFactory.h \brief Абстрактная фабрика билетов */
#pragma once
#include "Ticket.h"

namespace cinema {

/** \brief Абстрактная фабрика (паттерн "Фабричный метод") */
class TicketFactory {
public:
    /** \brief Виртуальный деструктор */
    virtual ~TicketFactory() {}
    /** \param basePrice Базовая цена \return Новый билет (владелец — вызывающий) */
    virtual Ticket* createTicket(double basePrice) const = 0;
};

} //namespace cinema