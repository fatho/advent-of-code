#include <aoc/runner.hpp>
#include <doctest/doctest.h>

#include <string>
#include <utility>
#include <vector>

TEST_SUITE("day02") {
    TEST_CASE("part 1 example") {
        const std::vector<std::pair<std::string, std::string>> examples{
            {"obbvb", "16"},
            {"roygbv", "11"},
            {"vbgyor", "30"},
            {"vvvvvv", "35"},
        };
        for (auto [input, output] : examples) {
            CHECK(aoc::run(2, aoc::part_t::one, input) == output);
        }
    }
    TEST_CASE("part 2 example") {
        const std::vector<std::pair<std::string, std::string>> examples{
            {"rybryb", "32"},
            {"vrvbvg", "33"},
            {"groovyyoyo", "55"},
            {"roygbvroygbvroygbv", "103"},
        };
        for (auto [input, output] : examples) {
            CHECK(aoc::run(2, aoc::part_t::two, input) == output);
        }
    }
}
