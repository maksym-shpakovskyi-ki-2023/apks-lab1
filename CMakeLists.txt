cmake_minimum_required(VERSION 3.21)

project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(HELLO_BUILD_TESTS "Build the test suite" ON)

add_library(calc STATIC
    src/calc.cpp
)
target_include_directories(calc
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(hello
    src/main.cpp
)
target_link_libraries(hello PRIVATE calc)

if(HELLO_BUILD_TESTS)
    include(FetchContent)
    if(WIN32)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    endif()

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
    )
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(calc_tests
        tests/calc_test.cpp
    )
    target_link_libraries(calc_tests PRIVATE calc GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(calc_tests)
endif()
