/** \file Session.cpp \brief Реализация сеанса */
#include "cinema/Session.h"

namespace cinema {

bool Session::overlaps(const Session& other) const {
    if (hall_.getNumber() != other.hall_.getNumber()) return false;
    return start_ < other.getEnd() && other.getStart() < getEnd();
}

} //namespace cinema