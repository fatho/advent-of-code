#pragma once

#include "aoc/terminal.hpp"

#include <functional>
#include <optional>
#include <ostream>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>
namespace aoc {

using value_receiver_t = std::function<bool(std::string_view)>;

struct OptionDef {
    std::string long_opt;
    std::optional<std::string> short_opt{};
    std::string metavar{"value"};
    std::string description{};
    std::optional<std::string> default_value{};
    value_receiver_t target;
};

template <typename Int, typename Pred>
auto mk_int_arg(Int& target, Pred pred) {
    return [&target, pred = std::move(pred)](std::string_view text) -> bool {
        const auto [end, ec] = std::from_chars(text.data(), text.data() + text.size(), target);
        return ec == std::errc{} && end == text.data() + text.size() && pred(target);
    };
}
template <typename Int>
auto mk_int_arg(Int& target) {
    return mk_int_arg(target, [](const Int&) { return true; });
}

struct CliDef {
    std::string prog_name;
    std::string prog_version;
    std::string prog_description;
    bool colors{true};

    // TODO: Support flags and args
    std::vector<OptionDef> options;

    void parse_or_die(int argc, char* argv[]) const;  // NOLINT
    void parse_or_die(const std::span<const std::string_view>) const;

    friend std::ostream& operator<<(std::ostream& os, const CliDef& ind);

    [[nodiscard]] std::string_view if_color(AnsiColor color) const;
};

}  // namespace aoc
