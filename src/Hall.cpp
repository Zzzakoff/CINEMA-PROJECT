/** \file Hall.cpp \brief Реализация кинозала */
#include "cinema/Hall.h"
#include <stdexcept>

namespace cinema {

Hall::Hall(int number, int rows, int seatsPerRow) : number_(number), rows_(rows), seatsPerRow_(seatsPerRow) {
    if (rows <= 0 || seatsPerRow <= 0) throw std::invalid_argument("Hall: rows and seatsPerRow must be positive");
    seats_.reserve(rows * seatsPerRow);
    for (int r = 1; r <= rows; ++r) {
        for (int s = 1; s <= seatsPerRow; ++s) {
            Seat::Type type = (r <= rows / 3) ? Seat::Type::Vip : Seat::Type::Regular;
            double price = (type == Seat::Type::Vip) ? 500.0 : 300.0;
            seats_.push_back(new Seat(r, s, type, price));
        }
    }
}

Hall::~Hall() {
    for (Seat* s : seats_) delete s;
}

Seat& Hall::getSeat(int row, int number) {
    if (row < 1 || row > rows_ || number < 1 || number > seatsPerRow_)
        throw std::out_of_range("Hall::getSeat: index out of range");
    return *seats_[(row - 1) * seatsPerRow_ + (number - 1)];
}

const Seat& Hall::getSeat(int row, int number) const {
    if (row < 1 || row > rows_ || number < 1 || number > seatsPerRow_)
        throw std::out_of_range("Hall::getSeat: index out of range");
    return *seats_[(row - 1) * seatsPerRow_ + (number - 1)];
}

} //namespace cinema