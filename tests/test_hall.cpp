/** \file test_hall.cpp \brief Тесты класса Hall */
#include <gtest/gtest.h>
#include <stdexcept>
#include "cinema/Hall.h"

using namespace cinema;

TEST(HallTest, ConstructorCreatesCorrectNumberOfSeats) {
    Hall h(1, 4, 5);
    EXPECT_EQ(h.getNumber(), 1);
    EXPECT_EQ(h.getRows(), 4);
    EXPECT_EQ(h.getSeatsPerRow(), 5);
    EXPECT_EQ(h.getSeats().size(), 20u);
}

TEST(HallTest, GetSeatReturnsCorrectSeat) {
    Hall h(1, 4, 5);
    Seat& s = h.getSeat(2, 3);
    EXPECT_EQ(s.getRow(), 2);
    EXPECT_EQ(s.getNumber(), 3);
}

TEST(HallTest, GetSeatOutOfRangeThrows) {
    Hall h(1, 4, 5);
    EXPECT_THROW(h.getSeat(0, 1), std::out_of_range);
    EXPECT_THROW(h.getSeat(5, 1), std::out_of_range);
    EXPECT_THROW(h.getSeat(1, 0), std::out_of_range);
    EXPECT_THROW(h.getSeat(1, 6), std::out_of_range);
}

TEST(HallTest, ConstGetSeatWorks) {
    Hall h(1, 2, 2);
    const Hall& ch = h;
    const Seat& s = ch.getSeat(1, 1);
    EXPECT_EQ(s.getRow(), 1);
    EXPECT_EQ(s.getNumber(), 1);
}

TEST(HallTest, VipSeatsInFirstRows) {
    Hall h(1, 9, 5);
    EXPECT_EQ(h.getSeat(1, 1).getType(), Seat::Type::Vip);
    EXPECT_EQ(h.getSeat(9, 1).getType(), Seat::Type::Regular);
    EXPECT_GT(h.getSeat(1, 1).getPrice(), h.getSeat(9, 1).getPrice());
}

TEST(HallTest, InvalidDimensionsThrow) {
    EXPECT_THROW(Hall(1, 0, 5), std::invalid_argument);
    EXPECT_THROW(Hall(1, 5, 0), std::invalid_argument);
    EXPECT_THROW(Hall(1, -1, 5), std::invalid_argument);
}

TEST(HallTest, SeatsAreIndependent) {
    Hall h(1, 2, 2);
    h.getSeat(1, 1).book();
    EXPECT_TRUE(h.getSeat(1, 1).isBooked());
    EXPECT_FALSE(h.getSeat(1, 2).isBooked());
    EXPECT_FALSE(h.getSeat(2, 1).isBooked());
}