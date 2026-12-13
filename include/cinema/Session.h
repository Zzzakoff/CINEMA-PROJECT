/** \file Session.h \brief Сеанс */
#pragma once
#include <chrono>
#include <set>
#include <utility>
#include "Movie.h"
#include "Hall.h"

namespace cinema {

/** \brief Сеанс: фильм + зал + время начала */
class Session {
public:
    /** \param id Идентификатор \param movie Фильм \param hall Зал \param start Время начала */
    Session(int id, const Movie& movie, Hall& hall, std::chrono::system_clock::time_point start) 
        : id_(id), movie_(movie), hall_(hall), start_(start) {}

    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

    /** \return Идентификатор сеанса */
    int getId() const { return id_; }
    /** \return Фильм */
    const Movie& getMovie() const { return movie_; }
    /** \return Зал */
    Hall& getHall() { return hall_; }
    /** \overload */
    const Hall& getHall() const { return hall_; }
    /** \return Время начала */
    std::chrono::system_clock::time_point getStart() const { return start_; }
    /** \return Время окончания */
    std::chrono::system_clock::time_point getEnd() const { return start_ + std::chrono::minutes(movie_.getDurationMinutes()); }
    /** \param other Другой сеанс \return true, если сеансы пересекаются по времени в одном зале */
    bool overlaps(const Session& other) const;

    /** \param row Ряд \param seat Место \return true, если место занято на этом сеансе */
    bool isSeatBooked(int row, int seat) const { return bookedSeats_.count({row, seat}) > 0; }
    /** \param row Ряд \param seat Место */
    void bookSeat(int row, int seat) { bookedSeats_.insert({row, seat}); }
    /** \param row Ряд \param seat Место */
    void unbookSeat(int row, int seat) { bookedSeats_.erase({row, seat}); }

private:
    int id_;
    const Movie& movie_;
    Hall& hall_;
    std::chrono::system_clock::time_point start_;
    std::set<std::pair<int, int>> bookedSeats_; // Храним пары (ряд, место) для этого сеанса
};

} //namespace cinema