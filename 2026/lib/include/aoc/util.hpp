#pragma once

#include <format>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace aoc {

template <typename T>
std::string to_string(T val) {
    std::stringstream out{};
    out << std::move(val);
    return std::move(out).str();
}

template <typename T>
T parse_str(std::string_view text) {
    T value{};
    const auto [end, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (ec != std::errc{} || end != text.data() + text.size()) {
        throw std::invalid_argument(std::format("not a number: '{}'", text));
    }
    return value;
}

}  // namespace aoc
