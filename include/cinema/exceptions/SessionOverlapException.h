/** \file SessionOverlapException.h \brief Исключение "пересечение сеансов по времени". */
#pragma once
#include "CinemaException.h"

namespace cinema {

/** \brief Выбрасывается при пересечении сеансов в одном зале. */
class SessionOverlapException : public CinemaException {
public:
    /** \param hallNumber Номер зала. */
    explicit SessionOverlapException(int hallNumber) : CinemaException("Session overlaps existing session in hall " + std::to_string(hallNumber)) {}
};

} //namespace cinema