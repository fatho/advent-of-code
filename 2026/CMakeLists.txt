cmake_minimum_required(VERSION 4.2)
project(aoc2026 VERSION 1.0.0 LANGUAGES CXX)

# Use C++23 and enforce it
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_EXTENSIONS OFF)

# Make clangd work correctly
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#set(CMAKE_CXX_CLANG_TIDY "clang-tidy;-checks=*")


# Define artifact
add_executable(aoc2026
    src/day1.cpp
    src/day2.cpp
    src/day3.cpp
    src/main.cpp
    src/common/runner.cpp
    src/common/terminal.cpp
)

# Warn about everything
if(MSVC)
  target_compile_options(aoc2026 PRIVATE /W4 /WX)
else()
  target_compile_options(aoc2026 PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
