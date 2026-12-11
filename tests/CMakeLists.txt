include(FetchContent)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

FetchContent_MakeAvailable(googletest)

add_executable(
    rental_tests
    test_equipment.cpp
    test_date.cpp
    test_client.cpp
    test_contract.cpp
    test_fine_policy.cpp
    test_service.cpp
    test_repository.cpp
    test_factory.cpp
    test_pricing.cpp
    test_booking.cpp
    test_statistics.cpp
)

target_link_libraries(
    rental_tests
    PRIVATE
    rental_library
    GTest::gtest_main
)

target_compile_definitions(rental_tests PRIVATE DEMO_FILE="${PROJECT_SOURCE_DIR}/demo/rental_demo.txt")

include(GoogleTest)

gtest_discover_tests(rental_tests DISCOVERY_TIMEOUT 30)
