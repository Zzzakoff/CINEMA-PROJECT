/** \file User.h \brief Пользователь кинотеатра. */
#pragma once
#include <string>

namespace cinema {

/** \brief Пользователь (покупатель билета) */
class User {
public:
    /** \param id Идентификатор. \param name Имя. */
    User(int id, const std::string& name) : id_(id), name_(name) {}

    /** \return Идентификатор пользователя */
    int getId() const { return id_; }
    /** \return Имя пользователя */
    const std::string& getName() const { return name_; }

private:
    int id_;
    std::string name_;
};

} //namespace cinema