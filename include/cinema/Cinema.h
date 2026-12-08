/** \file Cinema.h \brief Управляющий класс кинотеатра */
#pragma once
#include <vector>
#include <optional>
#include <chrono>
#include "User.h"
#include "Movie.h"
#include "Hall.h"
#include "Session.h"
#include "Booking.h"
#include "TicketFactory.h"

namespace cinema {

/** \brief Кинотеатр: залы, фильмы, сеансы, брони */
class Cinema {
public:
    /** \brief Создаёт 3 зала и пул из 10 фильмов */
    Cinema();
    ~Cinema();

    Cinema(const Cinema&) = delete;
    Cinema& operator=(const Cinema&) = delete;

    /** \return Залы */
    const std::vector<Hall*>& getHalls() const { return halls_; }
    /** \return Фильмы */
    const std::vector<Movie*>& getMovies() const { return movies_; }
    /** \return Сеансы */
    const std::vector<Session*>& getSessions() const { return sessions_; }
    /** \return Брони */
    const std::vector<Booking*>& getBookings() const { return bookings_; }

    /** \param movie Фильм \param hall Зал \param start Время начала \return id сеанса \throws SessionOverlapException при пересечении */
    int addSession(const Movie& movie, Hall& hall, std::chrono::system_clock::time_point start);
    /** \param sessionId Сеанс \param row Ряд \param seatNumber Место \param user Пользователь \return id брони или nullopt \throws SeatOccupiedException если занято */
    std::optional<int> bookSeat(int sessionId, int row, int seatNumber, User& user);
    /** \param bookingId Идентификатор брони \throws BookingNotFoundException если не найдена */
    void cancelBooking(int bookingId);
    /** \param sessionId Сеанс \param row Ряд \param seatNumber Место \return true, если место свободно */
    bool isSeatAvailable(int sessionId, int row, int seatNumber) const;

private:
    std::vector<Hall*> halls_;
    std::vector<Movie*> movies_;
    std::vector<Session*> sessions_;
    std::vector<Booking*> bookings_;
    int nextSessionId_;
    int nextBookingId_;

    Session* findSession(int sessionId);
    const Session* findSession(int sessionId) const;
    Booking* findBooking(int bookingId);
};

} //namespace cinema