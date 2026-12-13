# \file CMakeLists.txt \brief Корневой сборочный файл проекта "Система бронирования мест в кинотеатре".
cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(cinema_booking VERSION 1.0.0 DESCRIPTION "Cinema seat booking system (OOP course project)" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX /EHsc /utf-8)
else()
    add_compile_options(-Wall -Wextra -Werror)
endif()

add_library(cinema_core STATIC src/Hall.cpp src/Session.cpp src/Booking.cpp src/Cinema.cpp)
target_include_directories(cinema_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
add_executable(cinema_app src/main.cpp)
target_link_libraries(cinema_app PRIVATE cinema_core)

enable_testing()
add_subdirectory(tests)

find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(doc COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} COMMENT "Generating API documentation with Doxygen" VERBATIM)
endif()