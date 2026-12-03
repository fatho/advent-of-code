#include <aoc/runner.hpp>
#include <doctest/doctest.h>

#include <string>

TEST_SUITE("day04") {
    constexpr auto example = R"()";

    TEST_CASE("part 1 example") {
        CHECK(aoc::run(4, 1, example) == "0");
    }
    TEST_CASE("part 2 example") {
        CHECK(aoc::run(4, 2, example) == "0");
    }
}
