#include "aoc/parser.hpp"

#include <aoc/runner.hpp>
#include <doctest/doctest.h>

#include <string_view>

TEST_SUITE("SplitRange") {
    TEST_CASE("Works on empty string") {
        const auto r = aoc::SplitRange("", ' ');
        auto it = r.begin();
        REQUIRE(it != r.end());
        CHECK(*it == "");
        ++it;
        REQUIRE(it == r.end());
    }
    TEST_CASE("works on simple string") {
        const auto r = aoc::SplitRange("hello world", ' ');
        auto it = r.begin();
        REQUIRE(it != r.end());
        CHECK(*it == "hello");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "world");
        ++it;
        REQUIRE(it == r.end());
    }
    TEST_CASE("works on complex string") {
        const auto r = aoc::SplitRange("hello world foo  ", ' ');
        auto it = r.begin();
        REQUIRE(it != r.end());
        CHECK(*it == "hello");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "world");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "foo");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "");
        ++it;
        REQUIRE(it == r.end());
    }
    TEST_CASE("works on degenerate string") {
        const auto r = aoc::SplitRange("  ", ' ');
        auto it = r.begin();
        REQUIRE(it != r.end());
        CHECK(*it == "");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "");
        ++it;
        REQUIRE(it != r.end());
        CHECK(*it == "");
        ++it;
        REQUIRE(it == r.end());
    }
}
