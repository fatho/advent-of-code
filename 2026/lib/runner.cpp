#include <aoc/runner.hpp>

#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <utility>

namespace runner {

std::string day_impl::operator()(part_t p, const std::string& input) const {
    if (p == part_t::one) {
        return m_part_1(input);
    } else {
        return m_part_2(input);
    }
}

std::map<size_t, day_impl>& registry() {
    static std::map<size_t, day_impl> storage;
    return storage;
}

std::string run(size_t day, part_t part, const std::string& input) {
    return registry().at(day)(part, input);
}

register_day::register_day(size_t day, day_impl&& impl) {
    auto [it, inserted] = registry().try_emplace(day, std::move(impl));
    if (!inserted) {
        std::cerr << "Day already registered " << day << "\n";
        std::abort();
    }
}

}  // namespace runner
