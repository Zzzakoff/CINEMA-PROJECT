/** \file BookingNotFoundException.h \brief Исключение "бронь не найдена". */
#pragma once
#include "CinemaException.h"

namespace cinema {

/** \brief Выбрасывается при обращении к несуществующей брони. */
class BookingNotFoundException : public CinemaException {
public:
    /** \param bookingId Идентификатор брони. */
    explicit BookingNotFoundException(int bookingId) : CinemaException("Booking not found: id " + std::to_string(bookingId)) {}
};

} //namespace cinema