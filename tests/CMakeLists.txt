# \file tests/CMakeLists.txt \brief Тесты GoogleTest
include(FetchContent)
FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(cinema_tests test_seat.cpp test_hall.cpp test_session.cpp test_ticket.cpp test_booking.cpp test_cinema.cpp)
target_link_libraries(cinema_tests PRIVATE cinema_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(cinema_tests)