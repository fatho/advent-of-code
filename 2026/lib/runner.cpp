#include <aoc/runner.hpp>

#include <cstdlib>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

namespace aoc {

std::map<int, DayRunner>& registry() {
    static std::map<int, DayRunner> storage;
    return storage;
}

std::string run(int day, int part, const std::string& input) {
    const auto impl = registry().at(day);
    if (part == 1) {
        return impl.m_part_1(input);
    } else if (part == 2) {
        return impl.m_part_2(input);
    } else {
        throw std::invalid_argument("part must be 1 or 2");
    }
}

void register_impl(int day, DayRunner&& impl) {
    auto [it, inserted] = registry().try_emplace(day, std::move(impl));
    if (!inserted) {
        std::cerr << "Day already registered " << day << "\n";
        std::abort();
    }
}

}  // namespace aoc
