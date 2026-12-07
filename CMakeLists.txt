cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(cinema_booking VERSION 1.0.0 DESCRIPTION "Cinema seat booking system (OOP course project)" LANGUAGES CXX)

#стандарт языка и обязательное соответствие
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#строгие предупреждения
if (MSVC)
    add_compile_options(/W4 /WX /EHsc)
else()
    add_compile_options(-Wall -Wextra -Werror)
endif()

#библиотека с бизнес-логикой: её линкуют приложение, тесты
add_library(cinema_core STATIC
    src/User.cpp
    src/Movie.cpp
    src/Seat.cpp
    src/Hall.cpp
    src/Session.cpp
    src/Ticket.cpp
    src/RegularTicket.cpp
    src/VipTicket.cpp
    src/TicketFactory.cpp
    src/RegularTicketFactory.cpp
    src/VipTicketFactory.cpp
    src/Booking.cpp
    src/Cinema.cpp
)

target_include_directories(cinema_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

#исполняемый файл (демонстрационный сценарий)
add_executable(cinema_app src/main.cpp)
target_link_libraries(cinema_app PRIVATE cinema_core)

#тесты
enable_testing()
add_subdirectory(tests)

#doxygen (опционально): cmake --build build --target doc
find_package(Doxygen QUIET)
if (DOXYGEN_FOUND)
    add_custom_target(doc COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMENT "Generating API documentation with Doxygen" VERBATIM)
endif()