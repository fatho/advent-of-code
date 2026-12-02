#include <aoc/terminal.hpp>

#include <ostream>

std::ostream& operator<<(std::ostream& os, const tcol& c) {
    switch (c) {
        case tcol::RESET:
            os << color_constants::RESET;
            break;
        case tcol::BLACK:
            os << color_constants::BLACK;
            break;
        case tcol::RED:
            os << color_constants::RED;
            break;
        case tcol::GREEN:
            os << color_constants::GREEN;
            break;
        case tcol::YELLOW:
            os << color_constants::YELLOW;
            break;
        case tcol::BLUE:
            os << color_constants::BLUE;
            break;
        case tcol::MAGENTA:
            os << color_constants::MAGENTA;
            break;
        case tcol::CYAN:
            os << color_constants::CYAN;
            break;
        case tcol::WHITE:
            os << color_constants::WHITE;
            break;
        case tcol::BOLDBLACK:
            os << color_constants::BOLDBLACK;
            break;
        case tcol::BOLDRED:
            os << color_constants::BOLDRED;
            break;
        case tcol::BOLDGREEN:
            os << color_constants::BOLDGREEN;
            break;
        case tcol::BOLDYELLOW:
            os << color_constants::BOLDYELLOW;
            break;
        case tcol::BOLDBLUE:
            os << color_constants::BOLDBLUE;
            break;
        case tcol::BOLDMAGENTA:
            os << color_constants::BOLDMAGENTA;
            break;
        case tcol::BOLDCYAN:
            os << color_constants::BOLDCYAN;
            break;
        case tcol::BOLDWHITE:
            os << color_constants::BOLDWHITE;
            break;
    }
    return os;
}
