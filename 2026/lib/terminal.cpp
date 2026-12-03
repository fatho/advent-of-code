#include <aoc/terminal.hpp>

#include <ostream>

std::ostream& operator<<(std::ostream& os, const tcol& c) {
    switch (c) {
        case tcol::RESET:
            os << "\033[0m";
            break;
        case tcol::BLACK:
            os << "\033[30m";
            break;
        case tcol::RED:
            os << "\033[31m";
            break;
        case tcol::GREEN:
            os << "\033[32m";
            break;
        case tcol::YELLOW:
            os << "\033[33m";
            break;
        case tcol::BLUE:
            os << "\033[34m";
            break;
        case tcol::MAGENTA:
            os << "\033[35m";
            break;
        case tcol::CYAN:
            os << "\033[36m";
            break;
        case tcol::WHITE:
            os << "\033[37m";
            break;
        case tcol::BOLDBLACK:
            os << "\033[1m\033[30m";
            break;
        case tcol::BOLDRED:
            os << "\033[1m\033[31m";
            break;
        case tcol::BOLDGREEN:
            os << "\033[1m\033[32m";
            break;
        case tcol::BOLDYELLOW:
            os << "\033[1m\033[33m";
            break;
        case tcol::BOLDBLUE:
            os << "\033[1m\033[34m";
            break;
        case tcol::BOLDMAGENTA:
            os << "\033[1m\033[35m";
            break;
        case tcol::BOLDCYAN:
            os << "\033[1m\033[36m";
            break;
        case tcol::BOLDWHITE:
            os << "\033[1m\033[37m";
            break;
    }
    return os;
}
