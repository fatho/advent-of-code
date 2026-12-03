#include <aoc/runner.hpp>
#include <doctest/doctest.h>

TEST_SUITE("day01") {
    constexpr auto example = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

    TEST_CASE("part 1 example") {
        CHECK(aoc::run(1, aoc::part_t::one, example) == "186276");
    }
    TEST_CASE("part 2 example") {
        CHECK(aoc::run(1, aoc::part_t::two, example) == "193050");
    }
}
