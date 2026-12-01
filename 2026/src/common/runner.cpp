#include "runner.hpp"

std::string day_impl::operator()(part_t p, const std::string& input) const {
    if (p == part_t::one) {
        return part_1(input);
    } else {
        return part_2(input);
    }
}