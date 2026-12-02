#include "common/runner.hpp"
#include "common/util.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>

namespace {
// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v)
constexpr size_t NCOLORS = 6;
constexpr std::array<char, NCOLORS> COLORS{'r', 'o', 'y', 'g', 'b', 'v'};

size_t color_char_to_index(char ch) {
    const auto it = std::ranges::find(COLORS, ch);
    if (it == COLORS.end()) {
        throw std::invalid_argument("invalid color");
    } else {
        return it - COLORS.begin();
    }
}

std::string run_part_1(const std::string& input) {
    size_t current_position{0};
    size_t total_distance{0};

    for (const char ch : input) {
        const size_t next_color{color_char_to_index(ch)};
        const size_t wraparound{(current_position >= next_color) * NCOLORS};
        total_distance += (wraparound + next_color - current_position);
        current_position = next_color;
    }

    return util::to_string(total_distance);
}

std::string run_part_2([[maybe_unused]] const std::string& input) {
    std::array<size_t, NCOLORS> fuel{0};
    for (const char ch : input) {
        fuel.at(color_char_to_index(ch)) += 1;
    }
    size_t total_distance{0};
    size_t current_position{0};
    // Starting at red, iterate colors in reverse order
    for (const size_t check_color : {0, 5, 4, 3, 2, 1}) {
        if (fuel.at(check_color) == 0) {
            continue;
        }
        // Initially move to new color
        total_distance += check_color > current_position ? check_color - current_position
                                                         : check_color + 6 - current_position;
        current_position = check_color;
        // Repeat remaining instructions
        total_distance += (fuel.at(check_color) - 1) * NCOLORS;
    }

    return util::to_string(total_distance);
}

const runner::register_day registration{2,
                                        {run_part_1,
                                         run_part_2,
                                         {
                                             {"obbvb", {"16", std::nullopt}},
                                             {"roygbv", {"11", std::nullopt}},
                                             {"vbgyor", {"30", std::nullopt}},
                                             {"vvvvvv", {"35", std::nullopt}},
                                             {"rybryb", {std::nullopt, "32"}},
                                             {"vrvbvg", {std::nullopt, "33"}},
                                             {"groovyyoyo", {std::nullopt, "55"}},
                                             {"roygbvroygbvroygbv", {std::nullopt, "103"}},
                                         }}};

}  // namespace
