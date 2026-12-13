/** \file test_session.cpp \brief Тесты класса Session */
#include <gtest/gtest.h>
#include <chrono>
#include "cinema/Session.h"

using namespace cinema;
using std::chrono::system_clock;
using std::chrono::minutes;

static system_clock::time_point makeTime(int hoursFromEpoch) {
    return system_clock::time_point(std::chrono::hours(hoursFromEpoch));
}

TEST(SessionTest, ConstructorStoresFields) {
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    system_clock::time_point start = makeTime(1000);
    Session s(1, m, h, start);
    EXPECT_EQ(s.getId(), 1);
    EXPECT_EQ(s.getMovie().getTitle(), "Inception");
    EXPECT_EQ(s.getHall().getNumber(), 1);
    EXPECT_EQ(s.getStart(), start);
}

TEST(SessionTest, EndTimeIsStartPlusDuration) {
    Movie m("Inception", 148);
    Hall h(1, 5, 5);
    system_clock::time_point start = makeTime(1000);
    Session s(1, m, h, start);
    EXPECT_EQ(s.getEnd(), start + minutes(148));
}

TEST(SessionTest, OverlapsSameHallWhenIntersecting) {
    Movie m1("A", 120);
    Movie m2("B", 120);
    Hall h(1, 5, 5);
    Session s1(1, m1, h, makeTime(0));
    Session s2(2, m2, h, makeTime(1)); //1 час после начала s1, s1 ещё идёт
    EXPECT_TRUE(s1.overlaps(s2));
    EXPECT_TRUE(s2.overlaps(s1));
}

TEST(SessionTest, DoesNotOverlapSameHallWhenBackToBack) {
    Movie m1("A", 120);
    Movie m2("B", 120);
    Hall h(1, 5, 5);
    Session s1(1, m1, h, makeTime(0));
    Session s2(2, m2, h, makeTime(2)); //ровно через 120 минут
    EXPECT_FALSE(s1.overlaps(s2));
    EXPECT_FALSE(s2.overlaps(s1));
}

TEST(SessionTest, DoesNotOverlapDifferentHalls) {
    Movie m1("A", 120);
    Movie m2("B", 120);
    Hall h1(1, 5, 5);
    Hall h2(2, 5, 5);
    Session s1(1, m1, h1, makeTime(0));
    Session s2(2, m2, h2, makeTime(1));
    EXPECT_FALSE(s1.overlaps(s2));
    EXPECT_FALSE(s2.overlaps(s1));
}

TEST(SessionTest, OverlapsWhenContained) {
    Movie m1("A", 180);
    Movie m2("B", 60);
    Hall h(1, 5, 5);
    Session s1(1, m1, h, makeTime(0));
    Session s2(2, m2, h, makeTime(1)); //s2 внутри s1
    EXPECT_TRUE(s1.overlaps(s2));
    EXPECT_TRUE(s2.overlaps(s1));
}

TEST(SessionTest, OverlapsWhenPartial) {
    Movie m1("A", 120);
    Movie m2("B", 120);
    Hall h(1, 5, 5);
    Session s1(1, m1, h, makeTime(0));
    Session s2(2, m2, h, makeTime(1)); //s2 начинается до конца s1
    EXPECT_TRUE(s1.overlaps(s2));
}