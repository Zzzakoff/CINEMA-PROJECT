/** \file test_booking.cpp \brief Тесты класса Booking */
#include <gtest/gtest.h>
#include <chrono>
#include "cinema/Booking.h"
#include "cinema/RegularTicket.h"
#include "cinema/VipTicket.h"

using namespace cinema;
using std::chrono::system_clock;
using std::chrono::minutes;

static system_clock::time_point makeTime(int hours) { return system_clock::time_point(std::chrono::hours(hours)); }

static Booking* makeBooking(int id, User& u, Session& s, Seat& seat, Ticket* t) {
    return new Booking(id, u, s, seat, t);
}

TEST(BookingTest, ConstructorStoresFields) {
    User u(1, "Alice");
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    Session s(1, m, h, makeTime(0));
    Seat& seat = h.getSeat(1, 1);
    Ticket* t = new RegularTicket(300.0);
    Booking* b = makeBooking(1, u, s, seat, t);
    EXPECT_EQ(b->getId(), 1);
    EXPECT_EQ(b->getUser().getName(), "Alice");
    EXPECT_EQ(b->getSession().getId(), 1);
    EXPECT_EQ(b->getSeat().getNumber(), 1);
    EXPECT_EQ(b->getStatus(), Booking::Status::Active);
    delete b;
}

TEST(BookingTest, TotalEqualsTicketPrice) {
    User u(1, "Alice");
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    Session s(1, m, h, makeTime(0));
    Seat& seat = h.getSeat(1, 1);
    Ticket* t = new VipTicket(300.0, 150.0);
    Booking* b = makeBooking(1, u, s, seat, t);
    EXPECT_DOUBLE_EQ(b->getTotal(), 450.0);
    delete b;
}

TEST(BookingTest, CancelUnbooksSeatAndChangesStatus) {
    User u(1, "Alice");
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    Session s(1, m, h, makeTime(0));
    Seat& seat = h.getSeat(1, 1);
    seat.book();
    Ticket* t = new RegularTicket(300.0);
    Booking* b = makeBooking(1, u, s, seat, t);
    b->cancel();
    EXPECT_EQ(b->getStatus(), Booking::Status::Cancelled);
    EXPECT_FALSE(seat.isBooked());
    delete b;
}

TEST(BookingTest, CancelIsIdempotent) {
    User u(1, "Alice");
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    Session s(1, m, h, makeTime(0));
    Seat& seat = h.getSeat(1, 1);
    seat.book();
    Ticket* t = new RegularTicket(300.0);
    Booking* b = makeBooking(1, u, s, seat, t);
    b->cancel();
    b->cancel();
    EXPECT_EQ(b->getStatus(), Booking::Status::Cancelled);
    delete b;
}

TEST(BookingTest, CancelOnActiveUnbooksSeat) {
    User u(1, "Alice");
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    Session s(1, m, h, makeTime(0));
    Seat& seat = h.getSeat(2, 2);
    seat.book();
    Ticket* t = new RegularTicket(300.0);
    Booking* b = makeBooking(1, u, s, seat, t);
    EXPECT_TRUE(seat.isBooked());
    b->cancel();
    EXPECT_FALSE(seat.isBooked());
    delete b;
}