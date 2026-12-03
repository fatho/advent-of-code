#include <aoc/runner.hpp>

#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <utility>

namespace aoc {

std::map<size_t, day_impl>& registry() {
    static std::map<size_t, day_impl> storage;
    return storage;
}

std::string run(size_t day, part_t part, const std::string& input) {
    auto impl = registry().at(day);
    if (part == part_t::one) {
        return impl.m_part_1(input);
    } else {
        return impl.m_part_2(input);
    }
}

void register_impl(size_t day, day_impl&& impl) {
    auto [it, inserted] = registry().try_emplace(day, std::move(impl));
    if (!inserted) {
        std::cerr << "Day already registered " << day << "\n";
        std::abort();
    }
}

}  // namespace aoc
