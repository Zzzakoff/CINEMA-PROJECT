#define _CRT_SECURE_NO_WARNINGS
/** \file main.cpp \brief Демонстрационный сценарий с консольным интерфейсом */
#include <iostream>
#include <chrono>
#include <iomanip>
#include <optional>
#include <string>
#include <vector>
#include <limits>
#include <ctime>
#include "cinema/Cinema.h"
#include "cinema/exceptions/CinemaException.h"
#include "cinema/exceptions/SessionOverlapException.h"
#include "cinema/exceptions/SeatOccupiedException.h"
#include "cinema/exceptions/BookingNotFoundException.h"

using namespace cinema;

static void printLine() {
    std::cout << "\n______________________________________________________\n";
}

// Форматирование времени (ЧЧ:ММ)
static std::string formatTime(std::chrono::system_clock::time_point tp) {
    std::time_t t = std::chrono::system_clock::to_time_t(tp);
    std::tm tm = *std::localtime(&t);
    char buf[6];
    std::strftime(buf, sizeof(buf), "%H:%M", &tm);
    return std::string(buf);
}

// Отрисовка схемы зала
static void drawHallMap(const Cinema& cinema, int sessionId) {
    const Session* session = nullptr;
    for (const Session* s : cinema.getSessions()) {
        if (s->getId() == sessionId) { session = s; break; }
    }
    if (!session) return;

    const Hall& hall = session->getHall();
    const Movie& movie = session->getMovie();
    
    std::cout << "Сеанс ID: " << sessionId << " | Фильм: " << movie.getTitle() 
              << " | Зал: " << hall.getNumber() << "\n";
    std::cout << "Время: " << formatTime(session->getStart()) << " - " << formatTime(session->getEnd()) << "\n\n";

    std::cout << "       "; 
    for (int s = 1; s <= hall.getSeatsPerRow(); ++s) std::cout << std::setw(3) << s;
    std::cout << "\n";

    for (int r = 1; r <= hall.getRows(); ++r) {
        std::cout << "Ряд " << std::setw(2) << r << "  ";
        for (int s = 1; s <= hall.getSeatsPerRow(); ++s) {
            const Seat& seat = hall.getSeat(r, s);
            bool isVip = (seat.getType() == Seat::Type::Vip);
            if (session->isSeatBooked(r, s)) {
                std::cout << (isVip ? "[*]" : "[X]");
            } else {
                std::cout << (isVip ? "[V]" : "[ ]");
            }
        }
        std::cout << "\n";
    }
    std::cout << "\nЛегенда: [ ] - свободно, [X] - занято, [V] - VIP свободно, [*] - VIP занято\n";
}

// Вывод списка команд в зависимости от текущего экрана
static void printHelp(int state) {
    std::cout << "\nДоступные команды:\n";
    if (state == 0) {
        std::cout << "  hall <номер>       - войти в зал (напр.: hall 1)\n";
    } else if (state == 1) {
        std::cout << "  movie <id>         - выбрать сеанс/фильм (напр.: movie 1)\n";
        std::cout << "  back               - вернуться к выбору зала\n";
    } else if (state == 2) {
        std::cout << "  book <ряд> <место> - забронировать (напр.: book 3 5)\n";
        std::cout << "  cancel <id>        - отменить бронь (напр.: cancel 1)\n";
        std::cout << "  back               - вернуться к выбору фильма\n";
    }
    std::cout << "  help               - показать команды\n";
    std::cout << "  quit               - выход\n";
}

int main() {
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif

    Cinema cinema;
    User kolya(1, "Kolya");
    
    // Создаем сеансы
    std::chrono::system_clock::time_point base = std::chrono::system_clock::now() + std::chrono::hours(24);
    
    cinema.addSession(*cinema.getMovies()[0], *cinema.getHalls()[0], base);                      // ID 1. Зал 1. Начало
    cinema.addSession(*cinema.getMovies()[1], *cinema.getHalls()[0], base + std::chrono::hours(3)); // ID 2. Зал 1. Интерстеллар
    cinema.addSession(*cinema.getMovies()[2], *cinema.getHalls()[1], base);                      // ID 3. Зал 2. Матрица
    cinema.addSession(*cinema.getMovies()[3], *cinema.getHalls()[1], base + std::chrono::hours(4)); // ID 4. Зал 2. Дюна
    cinema.addSession(*cinema.getMovies()[4], *cinema.getHalls()[2], base);                      // ID 5. Зал 3. Довод

    int state = 0; 
    int currentHallNumber = 0;
    int currentSessionId = 0;

    std::string cmd;
    while (true) {
        printLine();

        if (state == 0) {
            std::cout << "ВЫБОР ЗАЛА\n\n";
            for (const Hall* h : cinema.getHalls()) {
                std::cout << "Зал " << h->getNumber() << ": " << h->getRows() << "x" << h->getSeatsPerRow() << " мест\n";
            }
            printHelp(0);
        } 
        else if (state == 1) {
            std::cout << "ЗАЛ " << currentHallNumber << "\n\n";
            std::cout << "Расписание сеансов:\n";
            for (const Session* s : cinema.getSessions()) {
                if (s->getHall().getNumber() == currentHallNumber) {
                    std::cout << "  ID " << std::setw(2) << s->getId() 
                              << " | " << std::setw(5) << formatTime(s->getStart()) 
                              << " - " << std::setw(5) << formatTime(s->getEnd()) 
                              << " | " << s->getMovie().getTitle() << "\n";
                }
            }
            printHelp(1);
        }
        else if (state == 2) {
            drawHallMap(cinema, currentSessionId);
            printHelp(2);
        }

        std::cout << "\n> ";
        if (!(std::cin >> cmd)) break; 

        if (cmd == "quit") break;
        else if (cmd == "help") printHelp(state);
        else if (cmd == "back") {
            if (state == 2) state = 1;
            else if (state == 1) state = 0;
        }
        else if (cmd == "hall" && state == 0) {
            int hNum;
            if (std::cin >> hNum) {
                if (hNum >= 1 && hNum <= 3) {
                    currentHallNumber = hNum;
                    state = 1;
                } else {
                    std::cout << "Ошибка: Зала с номером " << hNum << " не существует.\n";
                }
            } else {
                std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        else if (cmd == "movie" && state == 1) {
            int sId;
            if (std::cin >> sId) {
                bool found = false;
                for (const Session* s : cinema.getSessions()) {
                    if (s->getId() == sId && s->getHall().getNumber() == currentHallNumber) {
                        found = true; break;
                    }
                }
                if (found) {
                    currentSessionId = sId;
                    state = 2;
                } else {
                    std::cout << "Ошибка: Сеанса с ID " << sId << " нет в этом зале.\n";
                }
            } else {
                std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        else if (cmd == "book" && state == 2) {
            int r, s;
            if (std::cin >> r >> s) {
                try {
                    std::optional<int> bid = cinema.bookSeat(currentSessionId, r, s, kolya);
                    if (bid) std::cout << "Успех! Бронь #" << *bid << " создана.\n";
                    else std::cout << "Ошибка: неверный ряд или место.\n";
                } catch (const SeatOccupiedException& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
            } else {
                std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        } 
        else if (cmd == "cancel" && state == 2) {
            int bid;
            if (std::cin >> bid) {
                try {
                    cinema.cancelBooking(bid);
                    std::cout << "Бронь #" << bid << " отменена.\n";
                } catch (const BookingNotFoundException& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
            } else {
                std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        } 
        else if (cmd == "tickets") {
            std::cout << "\nСписок броней:\n";
            if (cinema.getBookings().empty()) {
                std::cout << "  (пока нет)\n";
            } else {
                for (const Booking* b : cinema.getBookings()) {
                    std::cout << "  Бронь #" << b->getId()
                    << " | user=" << b->getUser().getName()
                    << " | зал=" << b->getSession().getHall().getNumber()
                    << " | фильм=" << b->getSession().getMovie().getTitle()
                    << " | ticket=" << b->getTicket()->getDescription()
                    << " | total=" << std::fixed << std::setprecision(2) << b->getTotal()
                    << " | " << (b->getStatus() == Booking::Status::Active ? "активна" : "отменена")
                    << "\n";
                }
            }
        }else {
            std::cout << "Неизвестная команда. Введите 'help'.\n";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    return 0;
}