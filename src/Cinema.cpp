/** \file Cinema.cpp \brief Реализация кинотеатра */
#include "cinema/Cinema.h"
#include "cinema/RegularTicketFactory.h"
#include "cinema/VipTicketFactory.h"
#include "cinema/exceptions/SeatOccupiedException.h"
#include "cinema/exceptions/SessionOverlapException.h"
#include "cinema/exceptions/BookingNotFoundException.h"
#include <algorithm>

namespace cinema {

Cinema::Cinema() : nextSessionId_(1), nextBookingId_(1) {
    halls_.push_back(new Hall(1, 10, 12));
    halls_.push_back(new Hall(2, 8, 10));
    halls_.push_back(new Hall(3, 6, 8));

    const char* titles[10] = {"Начало", "Интерстеллар", "Матрица", "Дюна", "Довод", "Аватар", "Гладиатор", "Титаник", "Джокер", "Оппенгеймер"};
    int durations[10] = {148, 169, 136, 155, 150, 162, 155, 195, 122, 180};
    for (int i = 0; i < 10; ++i) movies_.push_back(new Movie(titles[i], durations[i]));
}

Cinema::~Cinema() {
    for (Hall* h : halls_) delete h;
    for (Movie* m : movies_) delete m;
    for (Session* s : sessions_) delete s;
    for (Booking* b : bookings_) delete b;
}

Session* Cinema::findSession(int sessionId) {
    for (Session* s : sessions_) if (s->getId() == sessionId) return s;
    return nullptr;
}

const Session* Cinema::findSession(int sessionId) const {
    for (const Session* s : sessions_) if (s->getId() == sessionId) return s;
    return nullptr;
}

Booking* Cinema::findBooking(int bookingId) {
    for (Booking* b : bookings_) if (b->getId() == bookingId) return b;
    return nullptr;
}

int Cinema::addSession(const Movie& movie, Hall& hall, std::chrono::system_clock::time_point start) {
    Session* candidate = new Session(nextSessionId_, movie, hall, start);
    for (Session* s : sessions_) {
        if (s->getHall().getNumber() == hall.getNumber() && s->overlaps(*candidate)) {
            delete candidate;
            throw SessionOverlapException(hall.getNumber());
        }
    }
    sessions_.push_back(candidate);
    return nextSessionId_++;
}

std::optional<int> Cinema::bookSeat(int sessionId, int row, int seatNumber, User& user) {
    Session* session = findSession(sessionId);
    if (!session) return std::nullopt;
    if (row < 1 || row > session->getHall().getRows()) return std::nullopt;
    if (seatNumber < 1 || seatNumber > session->getHall().getSeatsPerRow()) return std::nullopt;

    // Проверяем занятость именно НА СЕАНСЕ, а не в зале
    if (session->isSeatBooked(row, seatNumber)) throw SeatOccupiedException(row, seatNumber);

    Seat& seat = session->getHall().getSeat(row, seatNumber);
    
    TicketFactory* factory = (seat.getType() == Seat::Type::Vip) ? static_cast<TicketFactory*>(new VipTicketFactory()) : static_cast<TicketFactory*>(new RegularTicketFactory());
    Ticket* ticket = factory->createTicket(seat.getPrice());
    delete factory;

    // Бронируем на сеансе
    session->bookSeat(row, seatNumber);
    Booking* booking = new Booking(nextBookingId_, user, *session, seat, ticket);
    bookings_.push_back(booking);
    return nextBookingId_++;
}

void Cinema::cancelBooking(int bookingId) {
    Booking* booking = findBooking(bookingId);
    if (!booking) throw BookingNotFoundException(bookingId);
    booking->cancel();
}

bool Cinema::isSeatAvailable(int sessionId, int row, int seatNumber) const {
    const Session* session = findSession(sessionId);
    if (!session) return false;
    if (row < 1 || row > session->getHall().getRows()) return false;
    if (seatNumber < 1 || seatNumber > session->getHall().getSeatsPerRow()) return false;
    return !session->getHall().getSeat(row, seatNumber).isBooked();
}

} //namespace cinema