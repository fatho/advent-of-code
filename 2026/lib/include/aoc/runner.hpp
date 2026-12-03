#pragma once

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

enum class part_t {
    one,
    two,
};

namespace runner {

using example_output_t = std::optional<std::string>;
using example_expected_t = std::pair<example_output_t, example_output_t>;
using example_t = std::pair<std::string, example_expected_t>;

using run_part_t = std::function<std::string(const std::string&)>;

// TODO: use std::string_view
// TODO: allow returning int directly

class day_impl {
    run_part_t m_part_1;
    run_part_t m_part_2;
    std::vector<example_t> m_examples;

public:
    template <typename Fun1, typename Fun2>
    day_impl(Fun1 run_part_1, Fun2 run_part_2, std::initializer_list<example_t> examples)
        : m_part_1(run_part_1), m_part_2(run_part_2), m_examples(examples) {}

    std::string operator()(part_t p, const std::string& input) const;

    [[nodiscard]] inline const std::vector<example_t>& examples() const { return m_examples; }
};

std::map<size_t, day_impl>& registry();

std::string run(size_t day, part_t part, const std::string& input);

class register_day {
public:
    register_day(size_t day, day_impl&& impl);
};

}  // namespace runner
