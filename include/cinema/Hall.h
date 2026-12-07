/** \file Hall.h \brief Кинозал. */
#pragma once
#include <vector>
#include "Seat.h"

namespace cinema {

/** \brief Кинозал: набор мест с ценами по рядам */
class Hall {
public:
    /** \param number Номер зала. \param rows Число рядов. \param seatsPerRow Число мест в ряду. */
    Hall(int number, int rows, int seatsPerRow);
    ~Hall();

    /** \return Номер зала */
    int getNumber() const { return number_; }
    /** \return Число рядов */
    int getRows() const { return rows_; }
    /** \return Число мест в ряду */
    int getSeatsPerRow() const { return seatsPerRow_; }
    /** \param row Ряд (1-based) \param number Место (1-based) \return Ссылка на место */
    Seat& getSeat(int row, int number);
    /** \overload */
    const Seat& getSeat(int row, int number) const;
    /** \return Все места зала */
    const std::vector<Seat*>& getSeats() const { return seats_; }

private:
    int number_;
    int rows_;
    int seatsPerRow_;
    std::vector<Seat*> seats_;  //владеет местами; delete в деструкторе
};

} // namespace cinema