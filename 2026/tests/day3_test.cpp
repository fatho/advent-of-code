#include <aoc/runner.hpp>
#include <doctest/doctest.h>

TEST_SUITE("day01") {
    constexpr auto example = R"()";

    TEST_CASE("part 1 example") {
        CHECK(runner::run(3, part_t::one, example) == "TODO");
    }
    TEST_CASE("part 2 example") {
        CHECK(runner::run(3, part_t::two, example) == "TODO");
    }
}
