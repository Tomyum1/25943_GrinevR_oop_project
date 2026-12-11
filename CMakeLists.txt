cmake_minimum_required(VERSION 3.16)
project(SportRental LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

if(MSVC)
    string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(rental_library STATIC
    src/equipment.cpp
    src/bicycle.cpp
    src/skis.cpp
    src/snowboard.cpp
    src/skates.cpp
    src/date.cpp
    src/client.cpp
    src/rental_contract.cpp
    src/fine_policy.cpp
    src/booking.cpp
    src/price_calculator.cpp
    src/equipment_factory.cpp
    src/rental_service.cpp
    src/rental_statistics.cpp
    src/repository.cpp)
target_include_directories(rental_library PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

option(BUILD_GUI "Build Qt application" ON)
if(BUILD_GUI)
    set(CMAKE_AUTOMOC ON)
    find_package(Qt6 REQUIRED COMPONENTS Widgets Charts)

    add_executable(rental_app
        src/main.cpp
        src/main_window.cpp
        src/statistics_dialog.cpp
        src/rent_dialog.cpp
        src/return_dialog.cpp
        src/equipment_dialog.cpp
        src/client_dialog.cpp)
    target_link_libraries(rental_app PRIVATE rental_library Qt6::Widgets Qt6::Charts)
    file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/demo" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
endif()

option(BUILD_TESTS "Build GoogleTest tests" ON)
if(BUILD_TESTS)
    include(CTest)
    enable_testing()
    add_subdirectory(tests)
endif()
