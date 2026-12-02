# Automatically detect days
file(GLOB DAY_SOURCES CONFIGURE_DEPENDS days/day*.cpp)

add_library(aoc_days OBJECT ${DAY_SOURCES})
target_link_libraries(aoc_days PUBLIC aoc_core PRIVATE aoc_options)

add_executable(aoc main.cpp)
target_link_libraries(aoc PRIVATE aoc_days aoc_options)