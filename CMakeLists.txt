cmake_minimum_required(VERSION 3.20)
project(lob_engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type (Debug or Release)" FORCE)
endif()

# Optimization and sanitizer flags
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-O0 -g -fno-omit-frame-pointer)
else()
    add_compile_options(-O3 -DNDEBUG)
endif()

# Strict warnings ONLY for our own project targets (not FetchContent third-party deps)
set(LOB_WARNING_FLAGS -Wall -Wextra -Werror -pedantic)

# ------------------------------------------------------------------------------
# Core Limit Order Book Library
# ------------------------------------------------------------------------------
add_library(lob_core STATIC
    src/order_book.cpp
)
target_include_directories(lob_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(lob_core PRIVATE ${LOB_WARNING_FLAGS})

# ------------------------------------------------------------------------------
# Main Application Executable
# ------------------------------------------------------------------------------
add_executable(lob_app
    src/main.cpp
)
target_compile_options(lob_app PRIVATE ${LOB_WARNING_FLAGS})
target_link_libraries(lob_app PRIVATE
    lob_core
)

# ------------------------------------------------------------------------------
# Dependencies (GoogleTest & Google Benchmark)
# ------------------------------------------------------------------------------
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_Declare(
    googlebenchmark
    URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest googlebenchmark)

# ------------------------------------------------------------------------------
# Unit Tests (GoogleTest)
# ------------------------------------------------------------------------------
enable_testing()

add_executable(order_book_tests
    tests/order_book_tests.cpp
)
target_compile_options(order_book_tests PRIVATE ${LOB_WARNING_FLAGS})
target_link_libraries(order_book_tests PRIVATE
    lob_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(order_book_tests
    DISCOVERY_MODE PRE_TEST
    DISCOVERY_TIMEOUT 30
)


# ------------------------------------------------------------------------------
# Benchmarks (Google Benchmark)
# ------------------------------------------------------------------------------
add_executable(bench_lob
    benchmarks/bench_lob.cpp
)
target_compile_options(bench_lob PRIVATE ${LOB_WARNING_FLAGS})
target_link_libraries(bench_lob PRIVATE
    lob_core
    benchmark::benchmark_main
)
