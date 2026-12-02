cmake_minimum_required(VERSION 4.2)
project(aoc2026 VERSION 1.0.0 LANGUAGES CXX)

# Use C++23 and enforce it
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(AOC_SANITIZE   "Enable ASan + UBSan" OFF)
option(AOC_CLANG_TIDY "Run clang-tidy as part of the build" OFF)

add_library(aoc_options INTERFACE)

if(MSVC)
  target_compile_options(aoc2026 PRIVATE /W4 /WX)
  # TODO: is there something like address sanitizer for MSVC?
else()
  target_compile_options(aoc_options INTERFACE -Wall -Wextra -Wpedantic -Wshadow)
  if(AOC_SANITIZE)
    target_compile_options(aoc_options INTERFACE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(aoc_options INTERFACE -fsanitize=address,undefined)
  endif()
endif()

if(AOC_CLANG_TIDY)
  set(CMAKE_CXX_CLANG_TIDY clang-tidy)
endif()

# Define artifact
add_executable(aoc2026
    src/day1.cpp
    src/day2.cpp
    src/day3.cpp
    src/main.cpp
    src/common/runner.cpp
    src/common/terminal.cpp
)
target_link_libraries(aoc2026 PRIVATE aoc_options)