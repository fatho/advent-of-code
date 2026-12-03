#pragma once

#include <ostream>
#include <string_view>

enum class AnsiColor {
    None,
    Reset,
    Black,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White,
    BoldBlack,
    BoldRed,
    BoldGreen,
    BoldYellow,
    BoldBlue,
    BoldMagenta,
    BoldCyan,
    BoldWhite,
};

constexpr std::string_view ansi_color_sequence(AnsiColor color) {
    switch (color) {
        case AnsiColor::Reset:
            return "\033[0m";
        case AnsiColor::Black:
            return "\033[30m";
        case AnsiColor::Red:
            return "\033[31m";
        case AnsiColor::Green:
            return "\033[32m";
        case AnsiColor::Yellow:
            return "\033[33m";
        case AnsiColor::Blue:
            return "\033[34m";
        case AnsiColor::Magenta:
            return "\033[35m";
        case AnsiColor::Cyan:
            return "\033[36m";
        case AnsiColor::White:
            return "\033[37m";
        case AnsiColor::BoldBlack:
            return "\033[1m\033[30m";
        case AnsiColor::BoldRed:
            return "\033[1m\033[31m";
        case AnsiColor::BoldGreen:
            return "\033[1m\033[32m";
        case AnsiColor::BoldYellow:
            return "\033[1m\033[33m";
        case AnsiColor::BoldBlue:
            return "\033[1m\033[34m";
        case AnsiColor::BoldMagenta:
            return "\033[1m\033[35m";
        case AnsiColor::BoldCyan:
            return "\033[1m\033[36m";
        case AnsiColor::BoldWhite:
            return "\033[1m\033[37m";
        default:
            return "";
    }
}

std::ostream& operator<<(std::ostream& os, const AnsiColor& c);
