#include "aoc/parser.hpp"

#include <aoc/runner.hpp>

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <format>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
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

struct Button {
    Op op;
    // arguments are only valid for `Op`s that need them
    int64_t arg_num{0};
    std::string arg_replace_from{};
    std::string arg_replace_to{};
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
        const auto arg = aoc::parse_int<int64_t>(input.substr(1));
        return {.op = Op::Multiply, .arg_num = arg};
    } else if (input.starts_with('/')) {
        const auto arg = aoc::parse_int<int64_t>(input.substr(1));
        return {.op = Op::Divide, .arg_num = arg};
    } else if (input.contains("->")) {
        const auto mid = input.find("->");
        return {
            .op = Op::Replace,
            .arg_replace_from = std::string(input.substr(0, mid)),
            .arg_replace_to = std::string(input.substr(mid + 2)),
        };
    } else {
        const auto arg = aoc::parse_int<int64_t>(input);
        return {.op = Op::Append, .arg_num = arg};
    }
}

void press_button(Button button, std::string& display) {
    assert(display.size() > 0);

    int64_t value{0};
    std::string::size_type pos{0};
    switch (button.op) {
    case Op::Append:
        if (display == "0") {
            display.clear();
            std::format_to(std::back_inserter(display), "{}", button.arg_num);
        } else {
            display += std::to_string(button.arg_num);
        }
        break;
    case Op::Multiply:
        value = aoc::parse_int<int64_t>(display);
        display.clear();
        std::format_to(std::back_inserter(display), "{}", value * button.arg_num);
        break;
    case Op::Divide:
        value = aoc::parse_int<int64_t>(display);
        display.clear();
        std::format_to(std::back_inserter(display), "{}", value / button.arg_num);
        break;
    case Op::Replace:
        while ((pos = display.find(button.arg_replace_from, pos)) != std::string::npos) {
            display.replace(pos, button.arg_replace_from.size(), button.arg_replace_to);
            pos += button.arg_replace_to.size();
        }
        break;
    case Op::Octal:
        value = aoc::parse_int<int64_t>(display);
        display.clear();
        std::format_to(std::back_inserter(display), "{:o}", value);
        break;
    case Op::Backspace:
        display.erase(display.size() - 1);
        if (display.empty()) {
            display.push_back('0');
        }
        break;
    }
}

auto run_part_1(std::string_view input) {
    std::vector<Button> buttons;
    std::ranges::copy(
        aoc::SplitRange(input, ' ') | std::views::transform(parse_button),
        std::back_inserter(buttons)
    );

    std::string display{"0"};

    std::unordered_set<int64_t> unique_numbers{};

    // Figure out some template magic to do this in one go
    unique_numbers.insert(aoc::parse_int<int64_t>(display));
    for (auto&& btn : buttons) {
        display.clear();
        display.push_back('0');
        press_button(btn, display);
        unique_numbers.insert(aoc::parse_int<int64_t>(display));
    }
    for (auto&& [btn1, btn2] : std::views::cartesian_product(buttons, buttons)) {
        display.clear();
        display.push_back('0');
        press_button(btn1, display);
        press_button(btn2, display);
        unique_numbers.insert(aoc::parse_int<int64_t>(display));
    }
    for (auto&& [btn1, btn2, btn3] : std::views::cartesian_product(buttons, buttons, buttons)) {
        display.clear();
        display.push_back('0');
        press_button(btn1, display);
        press_button(btn2, display);
        press_button(btn3, display);
        unique_numbers.insert(aoc::parse_int<int64_t>(display));
    }

    int64_t result{0};
    for (const auto num : unique_numbers) {
        result += num;
    }

    return result;
}

auto run_part_2(std::string_view input) {
    std::vector<Button> buttons;
    std::ranges::copy(
        aoc::SplitRange(input, ' ') | std::views::transform(parse_button),
        std::back_inserter(buttons)
    );

    std::vector<bool> seen(10000, false);
    std::vector<std::pair<int64_t, Button&>> to_check;

    // Start at "0"
    seen.at(0) = true;
    to_check.reserve(buttons.size());
    for (auto&& btn : buttons) {
        to_check.emplace_back(0, btn);
    }

    std::string display{};
    while (!to_check.empty()) {
        auto [display_value, button] = to_check.back();
        to_check.pop_back();
        display.clear();
        std::format_to(std::back_inserter(display), "{}", display_value);
        press_button(button, display);
        if (display.size() > 4) {
            continue;
        }
        const auto new_display_value = aoc::parse_int<int64_t>(display);
        if (!seen.at(new_display_value)) {
            seen.at(new_display_value) = true;
            for (auto&& btn : buttons) {
                to_check.emplace_back(new_display_value, btn);
            }
        }
    }

    int64_t result{0};
    for (auto&& [value, number_seen] : std::views::enumerate(seen)) {
        if (number_seen) {
            result += value;
        }
    }

    return result;
}

const aoc::RegisterDay registration{5, run_part_1, run_part_2};

}  // namespace
