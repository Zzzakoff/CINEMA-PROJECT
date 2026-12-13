/** \file test_seat.cpp \brief Тесты класса Seat */
#include <gtest/gtest.h>
#include "cinema/Seat.h"

using namespace cinema;

TEST(SeatTest, ConstructorStoresFields) {
    Seat s(3, 5, Seat::Type::Vip, 500.0);
    EXPECT_EQ(s.getRow(), 3);
    EXPECT_EQ(s.getNumber(), 5);
    EXPECT_EQ(s.getType(), Seat::Type::Vip);
    EXPECT_DOUBLE_EQ(s.getPrice(), 500.0);
    EXPECT_FALSE(s.isBooked());
}

TEST(SeatTest, BookAndUnbook) {
    Seat s(1, 1, Seat::Type::Regular, 300.0);
    EXPECT_FALSE(s.isBooked());
    s.book();
    EXPECT_TRUE(s.isBooked());
    s.unbook();
    EXPECT_FALSE(s.isBooked());
}

TEST(SeatTest, BookIdempotent) {
    Seat s(1, 1, Seat::Type::Regular, 300.0);
    s.book();
    s.book();
    EXPECT_TRUE(s.isBooked());
    s.unbook();
    EXPECT_FALSE(s.isBooked());
}

TEST(SeatTest, RegularAndVipTypesDiffer) {
    Seat r(1, 1, Seat::Type::Regular, 300.0);
    Seat v(1, 1, Seat::Type::Vip, 500.0);
    EXPECT_NE(r.getType(), v.getType());
    EXPECT_LT(r.getPrice(), v.getPrice());
}