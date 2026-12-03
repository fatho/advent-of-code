#include <aoc/runner.hpp>

#include <cstddef>
#include <string_view>

namespace {

size_t run_part_1(std::string_view input) {
    return input.size();
}

size_t run_part_2(std::string_view input) {
    return input.size();
}

const aoc::RegisterDay registration{4, run_part_1, run_part_2};

}  // namespace
