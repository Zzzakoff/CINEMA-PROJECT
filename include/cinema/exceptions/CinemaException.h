/** \file CinemaException.h \brief Базовый класс исключений проекта */
#pragma once
#include <stdexcept>
#include <string>

namespace cinema {

/** \brief Базовое исключение предметной области. */
class CinemaException : public std::runtime_error {
public:
    /** \param message Текст ошибки. */
    explicit CinemaException(const std::string& message) : std::runtime_error(message) {}
};

} //namespace cinema