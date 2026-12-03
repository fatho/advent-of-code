#include <aoc/runner.hpp>
#include <doctest/doctest.h>

#include <string>
#include <vector>

TEST_SUITE("day03") {
    TEST_CASE("part 1 - one square") {
        const std::vector<std::string> one_square = {
            R"(#...#
.....
.....
.....
#...#)",
            R"(.#..#
.....
.....
.#..#
.....)",
            R"(.....
.....
.##..
.##..
.....)",
            R"(#.###
.##.#
##.##
.#.#.
.##.#)",
        };
        for (const auto& map : one_square) {
            CHECK(aoc::run(3, aoc::part_t::one, map) == "1");
        }
    }
    TEST_CASE("part 1 - two squares") {
        const std::vector<std::string> two_squares = {
            R"(#..#
.##.
.##.
#..#)",
            R"(#...#
.....
..#.#
.....
#.#.#)",
            R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)",
            R"(.##..
.##.#
.....
#.##.
..##.)",
        };
        for (const auto& map : two_squares) {
            CHECK(aoc::run(3, aoc::part_t::one, map) == "2");
        }
    }
    TEST_CASE("part 1 - five squares") {
        const std::vector<std::string> five_squares = {
            R"(#.#.#
.....
#.#.#
.....
#.#.#)",
        };
        for (const auto& map : five_squares) {
            CHECK(aoc::run(3, aoc::part_t::one, map) == "5");
        }
    }
    TEST_CASE("part 1 - 30 squares") {
        const std::vector<std::string> thirty_squares = {
            R"(#####
#####
#####
#####
#####)",
        };
        for (const auto& map : thirty_squares) {
            CHECK(aoc::run(3, aoc::part_t::one, map) == "30");
        }
    }

    TEST_CASE("part 2 - one square") {
        const std::vector<std::string> one_square = {
            R"(#...#
.....
.....
.....
#...#)",
            R"(.#...
....#
.....
#....
...#.)",
            R"(..#..
.....
#...#
.....
..#..)",
            R"(....#..
.......
#......
.......
......#
.......
..#....)",
        };
        for (const auto& map : one_square) {
            CHECK(aoc::run(3, aoc::part_t::two, map) == "1");
        }
    }
    TEST_CASE("part 2 - six squares") {
        const std::vector<std::string> six_squares = {
            R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)",
            R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)",
        };
        for (const auto& map : six_squares) {
            CHECK(aoc::run(3, aoc::part_t::two, map) == "6");
        }
    }
    TEST_CASE("part 2 - five squares") {
        const std::vector<std::string> five_squares = {
            R"(#.###
.##.#
##.##
.#.#.
.##.#)",
        };
        for (const auto& map : five_squares) {
            CHECK(aoc::run(3, aoc::part_t::two, map) == "5");
        }
    }
    TEST_CASE("part 2 - 196 squares") {
        const std::vector<std::string> many_squares = {
            R"(#######
#######
#######
#######
#######
#######
#######)",
        };
        for (const auto& map : many_squares) {
            CHECK(aoc::run(3, aoc::part_t::two, map) == "196");
        }
    }
}
