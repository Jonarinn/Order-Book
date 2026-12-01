cmake_minimum_required(VERSION 3.20)
project(lob_engine VERSION 0.1.0 LANGUAGES CXX)

# Enforce C++20 across all targets
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for clangd (Zed, VS Code, Neovim, CLion)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to Debug if no build type is specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type (Debug or Release)" FORCE)
endif()

# Strict compiler warnings (treated as errors)
add_compile_options(-Wall -Wextra -Werror -pedantic)

# Build-type specific optimization and sanitizer flags
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-O0 -g -fno-omit-frame-pointer -fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
else()
    add_compile_options(-O3 -march=native -DNDEBUG)
endif()

# ------------------------------------------------------------------------------
# Core Limit Order Book Library
# ------------------------------------------------------------------------------
add_library(lob_core STATIC
    src/order_book.cpp
)
target_include_directories(lob_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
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

add_executable(test_matching
    tests/test_matching.cpp
)
target_link_libraries(test_matching PRIVATE
    lob_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(test_matching)

# ------------------------------------------------------------------------------
# Benchmarks (Google Benchmark)
# ------------------------------------------------------------------------------
add_executable(bench_lob
    benchmarks/bench_lob.cpp
)
target_link_libraries(bench_lob PRIVATE
    lob_core
    benchmark::benchmark_main
)
