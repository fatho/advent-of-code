#include "runner.hpp"

#include <string>

std::string day_impl::operator()(part_t p, const std::string& input) const {
    if (p == part_t::one) {
        return m_part_1(input);
    } else {
        return m_part_2(input);
    }
}
