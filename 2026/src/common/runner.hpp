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

   public:
    template <typename Fun1, typename Fun2>
    day_impl(Fun1 run_part_1, Fun2 run_part_2)
        : part_1(run_part_1), part_2(run_part_2) {}

    std::string operator()(part_t p, const std::string& input) const;
};
