/** \file SeatOccupiedException.h \brief Исключение "место уже занято". */
#pragma once
#include "CinemaException.h"

namespace cinema {

/** \brief Выбрасывается при попытке забронировать занятое место. */
class SeatOccupiedException : public CinemaException {
public:
    /** \param row Номер ряда. \param number Номер места. */
    SeatOccupiedException(int row, int number) : CinemaException("Seat occupied: row " + std::to_string(row) + ", seat " + std::to_string(number)) {}
};

} //namespace cinema