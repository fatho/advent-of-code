#include <aoc/runner.hpp>

#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <utility>

namespace aoc {

std::map<size_t, DayRunner>& registry() {
    static std::map<size_t, DayRunner> storage;
    return storage;
}

std::string run(size_t day, part_t part, const std::string& input) {
    const auto impl = registry().at(day);
    if (part == part_t::one) {
        return impl.m_part_1(input);
    } else {
        return impl.m_part_2(input);
    }
}

void register_impl(size_t day, DayRunner&& impl) {
    auto [it, inserted] = registry().try_emplace(day, std::move(impl));
    if (!inserted) {
        std::cerr << "Day already registered " << day << "\n";
        std::abort();
    }
}

}  // namespace aoc
