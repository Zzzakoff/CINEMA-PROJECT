/** \file test_cinema.cpp \brief Тесты класса Cinema */
#include <gtest/gtest.h>
#include <chrono>
#include "cinema/Cinema.h"
#include "cinema/exceptions/SeatOccupiedException.h"
#include "cinema/exceptions/SessionOverlapException.h"
#include "cinema/exceptions/BookingNotFoundException.h"

using namespace cinema;
using std::chrono::system_clock;
using std::chrono::minutes;

static system_clock::time_point makeTime(int hours) { return system_clock::time_point(std::chrono::hours(hours)); }

TEST(CinemaTest, ConstructorCreatesHallsAndMovies) {
    Cinema c;
    EXPECT_EQ(c.getHalls().size(), 3u);
    EXPECT_EQ(c.getMovies().size(), 10u);
    EXPECT_EQ(c.getSessions().size(), 0u);
    EXPECT_EQ(c.getBookings().size(), 0u);
}

TEST(CinemaTest, HallsHaveDifferentSizes) {
    Cinema c;
    EXPECT_EQ(c.getHalls()[0]->getRows(), 10);
    EXPECT_EQ(c.getHalls()[1]->getRows(), 8);
    EXPECT_EQ(c.getHalls()[2]->getRows(), 6);
}

TEST(CinemaTest, AddSessionReturnsId) {
    Cinema c;
    int id = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_EQ(id, 1);
    EXPECT_EQ(c.getSessions().size(), 1u);
}

TEST(CinemaTest, AddSessionRejectsOverlap) {
    Cinema c;
    c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_THROW(c.addSession(*c.getMovies()[1], *c.getHalls()[0], makeTime(1001)), SessionOverlapException);
}

TEST(CinemaTest, AddSessionAllowsBackToBack) {
    Cinema c;
    int m0 = c.getMovies()[0]->getDurationMinutes();
    c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_NO_THROW(c.addSession(*c.getMovies()[1], *c.getHalls()[0], makeTime(1000 + m0 / 60)));
}

TEST(CinemaTest, AddSessionAllowsDifferentHalls) {
    Cinema c;
    c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_NO_THROW(c.addSession(*c.getMovies()[1], *c.getHalls()[1], makeTime(1000)));
}

TEST(CinemaTest, BookSeatReturnsId) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    std::optional<int> bid = c.bookSeat(sid, 1, 1, u);
    ASSERT_TRUE(bid.has_value());
    EXPECT_EQ(c.getBookings().size(), 1u);
}

TEST(CinemaTest, BookSeatOccupiedThrows) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    c.bookSeat(sid, 1, 1, u);
    EXPECT_THROW(c.bookSeat(sid, 1, 1, u), SeatOccupiedException);
}

TEST(CinemaTest, BookSeatInvalidSessionReturnsNullopt) {
    Cinema c;
    User u(1, "Alice");
    EXPECT_FALSE(c.bookSeat(999, 1, 1, u).has_value());
}

TEST(CinemaTest, BookSeatInvalidRowReturnsNullopt) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_FALSE(c.bookSeat(sid, 0, 1, u).has_value());
    EXPECT_FALSE(c.bookSeat(sid, 999, 1, u).has_value());
}

TEST(CinemaTest, BookSeatInvalidSeatNumberReturnsNullopt) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_FALSE(c.bookSeat(sid, 1, 0, u).has_value());
    EXPECT_FALSE(c.bookSeat(sid, 1, 999, u).has_value());
}

TEST(CinemaTest, BookSeatVipCreatesVipTicket) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    c.bookSeat(sid, 1, 1, u); // ряд 1 — VIP (первые rows/3)
    const Booking* b = c.getBookings().back();
    EXPECT_EQ(b->getTicket()->getDescription(), "VIP ticket");
}

TEST(CinemaTest, BookSeatRegularCreatesRegularTicket) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    c.bookSeat(sid, 10, 1, u); // последний ряд — Regular
    const Booking* b = c.getBookings().back();
    EXPECT_EQ(b->getTicket()->getDescription(), "Regular ticket");
}

TEST(CinemaTest, CancelBookingUnbooksSeat) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    int bid = *c.bookSeat(sid, 1, 1, u);
    EXPECT_FALSE(c.isSeatAvailable(sid, 1, 1));
    c.cancelBooking(bid);
    EXPECT_TRUE(c.isSeatAvailable(sid, 1, 1));
}

TEST(CinemaTest, CancelNonExistentBookingThrows) {
    Cinema c;
    EXPECT_THROW(c.cancelBooking(999), BookingNotFoundException);
}

TEST(CinemaTest, IsSeatAvailableForFreeSeat) {
    Cinema c;
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_TRUE(c.isSeatAvailable(sid, 1, 1));
}

TEST(CinemaTest, IsSeatAvailableFalseForOccupiedSeat) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    c.bookSeat(sid, 1, 1, u);
    EXPECT_FALSE(c.isSeatAvailable(sid, 1, 1));
}

TEST(CinemaTest, IsSeatAvailableFalseForInvalidSession) {
    Cinema c;
    EXPECT_FALSE(c.isSeatAvailable(999, 1, 1));
}

TEST(CinemaTest, MultipleBookingsInSameSession) {
    Cinema c;
    User a(1, "Alice"), b(2, "Bob");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    EXPECT_TRUE(c.bookSeat(sid, 1, 1, a).has_value());
    EXPECT_TRUE(c.bookSeat(sid, 1, 2, b).has_value());
    EXPECT_EQ(c.getBookings().size(), 2u);
}

TEST(CinemaTest, ReBookAfterCancelWorks) {
    Cinema c;
    User a(1, "Alice"), b(2, "Bob");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    int bid = *c.bookSeat(sid, 1, 1, a);
    c.cancelBooking(bid);
    EXPECT_TRUE(c.bookSeat(sid, 1, 1, b).has_value());
}