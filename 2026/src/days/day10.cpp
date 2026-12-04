#include <aoc/runner.hpp>

#include <string_view>

namespace {

auto run_part_1(std::string_view input) {
    return input.size();
}

auto run_part_2(std::string_view input) {
    return input.size();
}

const aoc::RegisterDay registration{10, run_part_1, run_part_2};

}  // namespace
