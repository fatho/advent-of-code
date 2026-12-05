#include <aoc/runner.hpp>
#include <doctest/doctest.h>

#include <string>

TEST_SUITE("day05") {
    constexpr auto example = R"([9] [*9] [/2] [1->9] [oct] [bksp])";
    TEST_CASE("part 1 example") {
        CHECK(aoc::run(5, 1, example) == "4268");
    }
    TEST_CASE("part 2 example") {
        CHECK(aoc::run(5, 2, example) == "35332647");
    }
}
