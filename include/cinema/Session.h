/** \file Session.h \brief Сеанс */
#pragma once
#include <chrono>
#include "Movie.h"
#include "Hall.h"

namespace cinema {

/** \brief Сеанс: фильм + зал + время начала */
class Session {
public:
    /** \param id Идентификатор \param movie Фильм \param hall Зал \param start Время начала */
    Session(int id, const Movie& movie, Hall& hall, std::chrono::system_clock::time_point start) : id_(id), movie_(movie), hall_(hall), start_(start) {}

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
    /** \return Время окончания (начало + длительность) */
    std::chrono::system_clock::time_point getEnd() const { return start_ + std::chrono::minutes(movie_.getDurationMinutes()); }
    /** \param other Другой сеанс \return true, если сеансы пересекаются по времени в одном зале */
    bool overlaps(const Session& other) const;
    Session(const Session&) = delete;
    Session& operator=(const Session&) = delete;

private:
    int id_;
    const Movie& movie_;
    Hall& hall_;
    std::chrono::system_clock::time_point start_;
};

} //namespace cinema