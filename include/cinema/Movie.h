/** \file Movie.h \brief Фильм. */
#pragma once
#include <string>

namespace cinema {

/** \brief Фильм с названием и длительностью */
class Movie {
public:
    /** \param title Название. \param durationMinutes Длительность в минутах */
    Movie(const std::string& title, int durationMinutes) : title_(title), durationMinutes_(durationMinutes) {}
    /** \return Название фильма */
    const std::string& getTitle() const { return title_; }
    /** \return Длительность в минутах */
    int getDurationMinutes() const { return durationMinutes_; }

private:
    std::string title_;
    int durationMinutes_;
};

} //namespace cinema