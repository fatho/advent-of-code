#include "aoc/parser.hpp"

#include <aoc/runner.hpp>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <flat_set>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

enum class Op {
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace,
};

using display_t = int32_t;

struct Button {
    Op op;
    // arguments are only valid for `Op`s that need them
    display_t arg1{0};
    display_t arg2{0};
};

Button parse_button(std::string_view input) {
    if (!input.starts_with('[') && input.ends_with(']')) {
        throw std::invalid_argument("not a button");
    }
    input = input.substr(1, input.size() - 2);

    if (input == "bksp") {
        return {.op = Op::Backspace};
    } else if (input == "oct") {
        return {.op = Op::Octal};
    } else if (input.starts_with('*')) {
        const auto arg = aoc::parse_int<display_t>(input.substr(1));
        return {.op = Op::Multiply, .arg1 = arg};
    } else if (input.starts_with('/')) {
        const auto arg = aoc::parse_int<display_t>(input.substr(1));
        return {.op = Op::Divide, .arg1 = arg};
    } else if (input.contains("->")) {
        const auto mid = input.find("->");
        const auto arg1 = aoc::parse_int<display_t>(input.substr(0, mid));
        const auto arg2 = aoc::parse_int<display_t>(input.substr(mid + 2));
        return {.op = Op::Replace, .arg1 = arg1, .arg2 = arg2};
    } else {
        const auto arg = aoc::parse_int<display_t>(input);
        return {.op = Op::Append, .arg1 = arg};
    }
}

display_t dec_to_oct_dec(display_t input) {
    display_t output{0};
    display_t scale{1};
    while (input != 0) {
        output += scale * (input % 8);
        input /= 8;
        scale *= 10;
    }
    return output;
}

display_t int_replace(display_t input, display_t search, display_t replace) {
    // Only works for single digits at the moment
    assert(search < 10 && replace < 10);
    if (input == 0 && search == 0) {
        return replace;
    }
    display_t output{0};
    display_t scale{1};
    while (input != 0) {
        auto digit = input % 10;
        if (digit == search) {
            digit = replace;
        }
        output += scale * digit;
        input /= 10;
        scale *= 10;
    }
    return output;
}

void press_button(Button button, display_t& display) {
    switch (button.op) {
    case Op::Append:
        if (display == 0) {
            display = button.arg1;
        } else {
            display = display * 10 + button.arg1;
        }
        break;
    case Op::Multiply:
        display *= button.arg1;
        break;
    case Op::Divide:
        display /= button.arg1;
        break;
    case Op::Replace:
        display = int_replace(display, button.arg1, button.arg2);
        break;
    case Op::Octal:
        display = dec_to_oct_dec(display);
        break;
    case Op::Backspace:
        display /= 10;
        break;
    }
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
                display_t display{previous_value};
                press_button(btn, display);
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
            display_t display = display_value;
            press_button(button, display);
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
