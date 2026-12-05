#include "aoc/parser.hpp"

#include <aoc/runner.hpp>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <flat_set>
#include <iterator>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <string_view>
#include <variant>
#include <vector>

namespace {

using display_t = int32_t;

namespace buttons {
struct Append {
    display_t arg;

    display_t apply(display_t input) const {
        return input == 0 ? arg : input * 10 + arg;
    }
};
struct Multiply {
    display_t arg;
    display_t apply(display_t input) const {
        return input * arg;
    }
};
struct Divide {
    display_t arg;
    display_t apply(display_t input) const {
        return input / arg;
    }
};
struct Replace {
    display_t from;
    display_t to;
    display_t apply(display_t input) const {
        // Only works for single digits at the moment
        assert(from < 10 && to < 10);
        if (input == 0 && from == 0) {
            return to;
        }
        display_t output{0};
        display_t scale{1};
        while (input != 0) {
            auto digit = input % 10;
            if (digit == from) {
                digit = to;
            }
            output += scale * digit;
            input /= 10;
            scale *= 10;
        }
        return output;
    }
};
struct Octal {
    display_t apply(display_t input) const {
        display_t output{0};
        display_t scale{1};
        while (input != 0) {
            output += scale * (input % 8);
            input /= 8;
            scale *= 10;
        }
        return output;
    }
};
struct Backspace {
    display_t apply(display_t input) const {
        return input / 10;
    }
};
}  // namespace buttons

using Button = std::variant<
    buttons::Append,
    buttons::Multiply,
    buttons::Divide,
    buttons::Replace,
    buttons::Octal,
    buttons::Backspace>;

Button parse_button(std::string_view input) {
    static const std::regex re(R"(\[(?:(bksp)|(oct)|(\d)|\*(\d)|/(\d)|(\d)->(\d))\])");

    std::match_results<std::string_view::const_iterator> m;
    if (!std::regex_match(input.begin(), input.end(), m, re)) {
        throw std::invalid_argument("not a button");
    }

    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
    const auto is_alt = [&m](int i) { return m[i].matched; };
    const auto arg = [&m](int i) { return m[i].str().at(0) - '0'; };
    // NOLINTEND(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)

    if (is_alt(1)) {
        return buttons::Backspace{};
    } else if (is_alt(2)) {
        return buttons::Octal{};
    } else if (is_alt(3)) {
        return buttons::Append{arg(3)};
    } else if (is_alt(4)) {
        return buttons::Multiply{arg(4)};
    } else if (is_alt(5)) {
        return buttons::Divide{arg(5)};
    } else if (is_alt(6)) {
        return buttons::Replace{arg(6), arg(7)};
    } else {
        throw std::invalid_argument("one of the groups should have matched");
    }
}

display_t press_button(const Button& any_button, display_t display) {
    return std::visit([display](auto button) { return button.apply(display); }, any_button);
}

auto run_part_1(std::string_view input) {
    std::vector<Button> buttons;
    std::ranges::copy(
        aoc::SplitRange(input, ' ') | std::views::transform(parse_button),
        std::back_inserter(buttons)
    );

    constexpr auto max_presses = 3uz;

    std::flat_set<display_t> unique_numbers{};
    std::array<std::flat_set<display_t>, max_presses> levels{};

    unique_numbers.insert(0);
    std::get<0>(levels).insert(0);

    int64_t result{0};
    for (auto level = 1uz; level <= max_presses; ++level) {
        for (const auto previous_value : levels.at(level - 1)) {
            for (auto&& btn : buttons) {
                const auto display = press_button(btn, previous_value);
                auto [_, inserted] = unique_numbers.insert(display);
                if (inserted) {
                    result += display;
                }
                if (level < levels.size()) {
                    levels.at(level).insert(display);
                }
            }
        }
    }

    return result;
}

auto run_part_2(std::string_view input) {
    std::vector<Button> buttons;
    std::ranges::copy(
        aoc::SplitRange(input, ' ') | std::views::transform(parse_button),
        std::back_inserter(buttons)
    );

    constexpr auto max_value = 10000;
    std::array<bool, max_value> seen{};
    static_assert(sizeof(seen) == max_value);  // check that it's just one byte per element

    // Start at "0"
    std::vector<display_t> to_check{0};
    seen.at(0) = true;

    int64_t result{0};
    while (!to_check.empty()) {
        const auto display_value = to_check.back();
        to_check.pop_back();

        for (auto&& button : buttons) {
            const auto display = press_button(button, display_value);
            if (display < 10000 && !seen.at(display)) {
                result += display;
                seen.at(display) = true;
                to_check.emplace_back(display);
            }
        }
    }

    return result;
}

const aoc::RegisterDay registration{5, run_part_1, run_part_2};

}  // namespace
