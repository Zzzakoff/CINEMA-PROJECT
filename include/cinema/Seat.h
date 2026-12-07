/** \file Seat.h \brief Место в зале. */
#pragma once

namespace cinema {

/** \brief Место в кинозале (ряд, номер, тип, цена, статус) */
class Seat {
public:
    /** \brief Тип места */
    enum class Type { Regular, Vip };
    /** \param row Ряд (1-based) \param number Место (1-based) \param type Тип \param price Цена */
    Seat(int row, int number, Type type, double price) : row_(row), number_(number), type_(type), price_(price), booked_(false) {}

    /** \return Ряд */
    int getRow() const { return row_; }
    /** \return Номер места */
    int getNumber() const { return number_; }
    /** \return Тип места */
    Type getType() const { return type_; }
    /** \return Цена */
    double getPrice() const { return price_; }
    /** \return true, если место забронировано */
    bool isBooked() const { return booked_; }
    /** \brief Забронировать место */
    void book() { booked_ = true; }
    /** \brief Освободить место */
    void unbook() { booked_ = false; }

private:
    int row_;
    int number_;
    Type type_;
    double price_;
    bool booked_;
};

} //namespace cinema