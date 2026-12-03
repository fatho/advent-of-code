#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <utility>

namespace aoc {

enum class part_t {
    one,
    two,
};

using example_output_t = std::optional<std::string>;
using example_expected_t = std::pair<example_output_t, example_output_t>;
using example_t = std::pair<std::string, example_expected_t>;

using run_part_t = std::function<std::string(const std::string&)>;

// TODO: use std::string_view
// TODO: allow returning int directly

struct day_impl {
    run_part_t m_part_1;
    run_part_t m_part_2;
};

std::map<size_t, day_impl>& registry();

std::string run(size_t day, part_t part, const std::string& input);

void register_impl(size_t day, day_impl&& impl);

class register_day {
public:
    template <typename Run1, typename Run2>
    register_day(size_t day, Run1 run1, Run2 run2) {
        day_impl impl{run1, run2};
        register_impl(day, std::move(impl));
    }
};

}  // namespace aoc
