#include <aoc/terminal.hpp>

#include <ostream>
#include <string_view>

std::ostream& operator<<(std::ostream& os, const AnsiColor& c) {
    return os << ansi_color_sequence(c);
}
