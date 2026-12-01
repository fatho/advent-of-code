#pragma once

#include <functional>
#include <string>

enum class part_t {
    one,
    two,
};

class day_impl {
    std::function<std::string(const std::string&)> part_1;
    std::function<std::string(const std::string&)> part_2;
    std::string m_example_input;
    std::string m_example_output_1;
    std::string m_example_output_2;

   public:
    template <typename Fun1, typename Fun2>
    day_impl(Fun1 run_part_1, Fun2 run_part_2)
        : part_1(run_part_1), part_2(run_part_2) {}

    template <typename Fun1, typename Fun2>
    day_impl(Fun1 run_part_1,
             Fun2 run_part_2,
             std::string example,
             std::string example_output_1)
        : part_1(run_part_1),
          part_2(run_part_2),
          m_example_input(example),
          m_example_output_1(example_output_1) {}

    template <typename Fun1, typename Fun2>
    day_impl(Fun1 run_part_1,
             Fun2 run_part_2,
             std::string example,
             std::string example_output_1,
             std::string example_output_2)
        : part_1(run_part_1),
          part_2(run_part_2),
          m_example_input(example),
          m_example_output_1(example_output_1),
          m_example_output_2(example_output_2) {}

    std::string operator()(part_t p, const std::string& input) const;

    inline const std::string& example_input() const { return m_example_input; }

    inline const std::string& example_output(part_t part) const {
        if (part == part_t::one) {
            return m_example_output_1;
        } else {
            return m_example_output_2;
        }
    }
};
