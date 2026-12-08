/** \file Booking.h \brief Бронь места на сеанс */
#pragma once
#include "User.h"
#include "Session.h"
#include "Ticket.h"

namespace cinema {

/** \brief Бронь: пользователь + сеанс + место + билет */
class Booking {
public:
    /** \brief Статус брони */
    enum class Status { Active, Cancelled };
    /** \param id Идентификатор \param user Пользователь \param session Сеанс \param seat Место \param ticket Билет (владелец - Booking) */
    Booking(int id, User& user, Session& session, Seat& seat, Ticket* ticket);
    ~Booking();

    Booking(const Booking&) = delete;
    Booking& operator=(const Booking&) = delete;
    Booking(Booking&& other) noexcept;
    Booking& operator=(Booking&& other) noexcept;

    /** \return Идентификатор брони */
    int getId() const { return id_; }
    /** \return Пользователь */
    User& getUser() { return user_; }
    /** \overload */
    const User& getUser() const { return user_; }
    /** \return Сеанс */
    Session& getSession() { return session_; }
    /** \overload */
    const Session& getSession() const { return session_; }
    /** \return Место */
    Seat& getSeat() { return seat_; }
    /** \overload */
    const Seat& getSeat() const { return seat_; }
    /** \return Билет */
    Ticket* getTicket() { return ticket_; }
    /** \overload */
    const Ticket* getTicket() const { return ticket_; }
    /** \return Статус брони */
    Status getStatus() const { return status_; }
    /** \return Сумма к оплате */
    double getTotal() const;
    /** \brief Отменить бронь */
    void cancel();

private:
    int id_;
    User& user_;
    Session& session_;
    Seat& seat_;
    Ticket* ticket_;
    Status status_;
};

} //namespace cinema