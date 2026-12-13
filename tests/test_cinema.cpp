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
}

TEST(CinemaTest, AddSessionRejectsOverlap) {
    Cinema c;
    c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    // Тот же зал, время начала через 5 минут — пересечение
    EXPECT_THROW(c.addSession(*c.getMovies()[1], *c.getHalls()[0], makeTime(1000) + minutes(5)), SessionOverlapException);
}

TEST(CinemaTest, BookSeatReturnsId) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    std::optional<int> bid = c.bookSeat(sid, 1, 1, u);
    ASSERT_TRUE(bid.has_value());
    EXPECT_EQ(c.getBookings().size(), 1u);
}

TEST(CinemaTest, CannotBookSameSeatTwiceOnSameSession) {
    Cinema c;
    User u1(1, "Alice");
    User u2(2, "Bob");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    
    c.bookSeat(sid, 1, 1, u1);
    // Попытка занять то же место на том же сеансе
    EXPECT_THROW(c.bookSeat(sid, 1, 1, u2), SeatOccupiedException);
}

TEST(CinemaTest, CanBookSameSeatOnDifferentSessionsInSameHall) {
    Cinema c;
    User u1(1, "Alice");
    User u2(2, "Bob");
    
    // Создаем два сеанса в ОДНОМ зале (в разное время)
    int sid1 = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    int sid2 = c.addSession(*c.getMovies()[1], *c.getHalls()[0], makeTime(2000));
    
    // Бронируем ОДНО И ТО ЖЕ место (1, 1) на разные сеансы
    EXPECT_TRUE(c.bookSeat(sid1, 1, 1, u1).has_value());
    EXPECT_TRUE(c.bookSeat(sid2, 1, 1, u2).has_value()); // Не должно быть исключения!
    
    EXPECT_EQ(c.getBookings().size(), 2u);
}

TEST(CinemaTest, CancelBookingFreesSeatOnlyForThatSession) {
    Cinema c;
    User u1(1, "Alice");
    User u2(2, "Bob");
    
    int sid1 = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    int sid2 = c.addSession(*c.getMovies()[1], *c.getHalls()[0], makeTime(2000));
    
    int bid1 = *c.bookSeat(sid1, 1, 1, u1);
    c.bookSeat(sid2, 1, 1, u2);
    
    // Отменяем первую бронь
    c.cancelBooking(bid1);
    
    // На первом сеансе место свободно
    EXPECT_TRUE(c.isSeatAvailable(sid1, 1, 1));
    // На втором сеансе оно все еще занято!
    EXPECT_FALSE(c.isSeatAvailable(sid2, 1, 1));
}

TEST(CinemaTest, BookSeatVipCreatesVipTicket) {
    Cinema c;
    User u(1, "Alice");
    int sid = c.addSession(*c.getMovies()[0], *c.getHalls()[0], makeTime(1000));
    c.bookSeat(sid, 1, 1, u); // Ряд 1 — VIP
    const Booking* b = c.getBookings().back();
    EXPECT_EQ(b->getTicket()->getDescription(), "VIP ticket");
}