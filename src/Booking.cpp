/** \file Booking.cpp \brief Реализация брони */
#include "cinema/Booking.h"

namespace cinema {

Booking::Booking(int id, User& user, Session& session, Seat& seat, Ticket* ticket):id_(id), user_(user), session_(session), seat_(seat), ticket_(ticket), status_(Status::Active) {}Booking::~Booking() { 
    delete ticket_; 
}

Booking::Booking(Booking&& other) noexcept:id_(other.id_), user_(other.user_), session_(other.session_), seat_(other.seat_), ticket_(other.ticket_), status_(other.status_) {
    other.ticket_ = nullptr;
}

Booking& Booking::operator=(Booking&& other) noexcept {
    if (this != &other) {
        delete ticket_;
        id_ = other.id_;
        // Убрали user_ = other.user_; session_ = other.session_; seat_ = other.seat_;
        // Ссылки инициализируются один раз и остаются привязанными к своим объектам.
        ticket_ = other.ticket_;
        status_ = other.status_;
        other.ticket_ = nullptr;
    }
    return *this;
}

double Booking::getTotal() const { return ticket_ ? ticket_->getPrice() : 0.0; }

void Booking::cancel() {
    if (status_ == Status::Active) {
        session_.unbookSeat(seat_.getRow(), seat_.getNumber()); // <--- ИЗМЕНЕНО
        status_ = Status::Cancelled;
    }
}

} //namespace cinema