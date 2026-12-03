#include <aoc/runner.hpp>
#include <aoc/util.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <stdexcept>
#include <string_view>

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

size_t run_part_1(std::string_view input) {
    size_t current_position{0};
    size_t total_distance{0};

    for (const char ch : input) {
        const size_t next_color{color_char_to_index(ch)};
        const size_t wraparound{(current_position >= next_color) * NCOLORS};
        total_distance += (wraparound + next_color - current_position);
        current_position = next_color;
    }

    return total_distance;
}

size_t run_part_2(std::string_view input) {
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

    return total_distance;
}

const aoc::register_day registration{
    2,
    run_part_1,
    run_part_2,
};

}  // namespace
