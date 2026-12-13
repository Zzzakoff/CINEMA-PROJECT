/** \file main.cpp \brief Демонстрационный сценарий */
#include <iostream>
#include <chrono>
#include <iomanip>
#include <optional>
#include <string>
#include <vector>
#include "cinema/Cinema.h"
#include "cinema/exceptions/CinemaException.h"
#include "cinema/exceptions/SessionOverlapException.h"
#include "cinema/exceptions/SeatOccupiedException.h"
#include "cinema/exceptions/BookingNotFoundException.h"

using namespace cinema;

static void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

static void printAvailableSeats(const Cinema& cinema, int sessionId, int row) {
    const Session* session = nullptr;
    for (const Session* s : cinema.getSessions()) {
        if (s->getId() == sessionId) { 
            session = s; 
            break; 
        }
    }
    if (!session) return;
    
    std::cout << "Free seats in row " << row << ": ";
    for (int num = 1; num <= session->getHall().getSeatsPerRow(); ++num) {
        if (cinema.isSeatAvailable(sessionId, row, num)) {
            std::cout << num << " ";
        }
    }
    std::cout << "\n";
}

int main() {
    Cinema cinema;
    User alice(1, "Alice");
    User bob(2, "Bob");

    printSeparator("Halls");
    for (const Hall* h : cinema.getHalls()) {
        std::cout << "Hall " << h->getNumber() << ": " << h->getRows() << "x" << h->getSeatsPerRow() << "\n";
    }

    printSeparator("Movies");
    for (const Movie* m : cinema.getMovies()) {
        std::cout << m->getTitle() << " (" << m->getDurationMinutes() << " min)\n";
    }

    printSeparator("Sessions");
    std::chrono::system_clock::time_point base = std::chrono::system_clock::now() + std::chrono::hours(24);
    
    int s1 = cinema.addSession(*cinema.getMovies()[0], *cinema.getHalls()[0], base);
    int s2 = cinema.addSession(*cinema.getMovies()[1], *cinema.getHalls()[0], base + std::chrono::minutes(200));
    int s3 = cinema.addSession(*cinema.getMovies()[2], *cinema.getHalls()[1], base);
    std::cout << "Added sessions: " << s1 << ", " << s2 << ", " << s3 << "\n";

    printSeparator("Overlap check");
    try {
        cinema.addSession(*cinema.getMovies()[3], *cinema.getHalls()[0], base + std::chrono::minutes(10));
    } catch (const SessionOverlapException& e) {
        std::cout << "Expected error: " << e.what() << "\n";
    }

    printSeparator("Booking");
    std::optional<int> b1 = cinema.bookSeat(s1, 1, 1, alice);
    std::optional<int> b2 = cinema.bookSeat(s1, 1, 2, bob);
    
    if (b1) std::cout << "Booking 1: " << *b1 << "\n"; else std::cout << "Booking 1: failed\n";
    if (b2) std::cout << "Booking 2: " << *b2 << "\n"; else std::cout << "Booking 2: failed\n";

    for (const Booking* b : cinema.getBookings()) {
        std::cout << "Booking " << b->getId() << ": user=" << b->getUser().getName()
                  << ", ticket=" << b->getTicket()->getDescription()
                  << ", total=" << std::fixed << std::setprecision(2) << b->getTotal() << "\n";
    }

    printSeparator("Occupied seat check");
    try {
        cinema.bookSeat(s1, 1, 1, bob);
    } catch (const SeatOccupiedException& e) {
        std::cout << "Expected error: " << e.what() << "\n";
    }

    printSeparator("Available seats after booking");
    printAvailableSeats(cinema, s1, 1);

    printSeparator("Cancel booking");
    cinema.cancelBooking(*b1);
    std::cout << "Booking " << *b1 << " cancelled\n";
    printAvailableSeats(cinema, s1, 1);

    printSeparator("Re-book after cancel");
    std::optional<int> b3 = cinema.bookSeat(s1, 1, 1, bob);
    if (b3) std::cout << "Booking 3: " << *b3 << "\n"; else std::cout << "Booking 3: failed\n";

    printSeparator("Cancel non-existent booking");
    try {
        cinema.cancelBooking(999);
    } catch (const BookingNotFoundException& e) {
        std::cout << "Expected error: " << e.what() << "\n";
    }

    printSeparator("Done");
    return 0;
}