/** \file test_ticket.cpp \brief Тесты иерархии Ticket и фабрик */
#include <gtest/gtest.h>
#include "cinema/RegularTicket.h"
#include "cinema/VipTicket.h"
#include "cinema/RegularTicketFactory.h"
#include "cinema/VipTicketFactory.h"

using namespace cinema;

TEST(RegularTicketTest, PriceAndDescription) {
    RegularTicket t(300.0);
    EXPECT_DOUBLE_EQ(t.getPrice(), 300.0);
    EXPECT_EQ(t.getDescription(), "Regular ticket");
}

TEST(VipTicketTest, PriceIncludesSurcharge) {
    VipTicket t(300.0, 150.0);
    EXPECT_DOUBLE_EQ(t.getPrice(), 450.0);
    EXPECT_EQ(t.getDescription(), "VIP ticket");
}

TEST(VipTicketTest, PriceIsBasePlusSurcharge) {
    VipTicket t(500.0, 250.0);
    EXPECT_DOUBLE_EQ(t.getPrice(), 750.0);
}

TEST(TicketPolymorphismTest, BasePointerCallsDerived) {
    Ticket* r = new RegularTicket(300.0);
    Ticket* v = new VipTicket(300.0, 150.0);
    EXPECT_DOUBLE_EQ(r->getPrice(), 300.0);
    EXPECT_DOUBLE_EQ(v->getPrice(), 450.0);
    EXPECT_EQ(r->getDescription(), "Regular ticket");
    EXPECT_EQ(v->getDescription(), "VIP ticket");
    delete r;
    delete v;
}

TEST(RegularTicketFactoryTest, CreatesRegularTicket) {
    RegularTicketFactory f;
    Ticket* t = f.createTicket(300.0);
    ASSERT_NE(t, nullptr);
    EXPECT_DOUBLE_EQ(t->getPrice(), 300.0);
    EXPECT_EQ(t->getDescription(), "Regular ticket");
    delete t;
}

TEST(VipTicketFactoryTest, CreatesVipTicketWithSurcharge) {
    VipTicketFactory f;
    Ticket* t = f.createTicket(300.0);
    ASSERT_NE(t, nullptr);
    EXPECT_DOUBLE_EQ(t->getPrice(), 450.0);
    EXPECT_EQ(t->getDescription(), "VIP ticket");
    delete t;
}

TEST(FactoryPolymorphismTest, BaseFactoryPointerCreatesCorrectTicket) {
    TicketFactory* rf = new RegularTicketFactory();
    TicketFactory* vf = new VipTicketFactory();
    Ticket* r = rf->createTicket(100.0);
    Ticket* v = vf->createTicket(100.0);
    EXPECT_DOUBLE_EQ(r->getPrice(), 100.0);
    EXPECT_DOUBLE_EQ(v->getPrice(), 150.0);
    delete r;
    delete v;
    delete rf;
    delete vf;
}

TEST(TicketDestructorTest, VirtualDestructorCalledThroughBase) {
    Ticket* t = new VipTicket(300.0, 150.0);
    delete t;  //тест не падает = ОК
    SUCCEED();
}