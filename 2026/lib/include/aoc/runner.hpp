#pragma once

#include <cstddef>
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace aoc {

enum class part_t {
    one,
    two,
};

using day_t = size_t;
using run_part_t = std::function<std::string(std::string_view)>;

struct DayRunner {
    run_part_t m_part_1;
    run_part_t m_part_2;
};

std::map<day_t, DayRunner>& registry();

std::string run(day_t day, part_t part, const std::string& input);

void register_impl(day_t day, DayRunner&& impl);

namespace detail {

template <typename Run>
auto wrap_to_string(Run run) {
    return [run = std::move(run)](std::string_view input) -> std::string {
        const auto ret = run(input);
        if constexpr (std::is_convertible<decltype(ret), std::string>()) {
            return ret;
        } else if constexpr (std::is_integral<decltype(ret)>()) {
            return std::to_string(ret);
        } else {
            static_assert(false,
                          "Invalid return type from solver function: must be convertible to "
                          "std::string or an integral type");
        }
    };
}
}  // namespace detail

class RegisterDay {
public:
    template <typename Run1, typename Run2>
    RegisterDay(day_t day, Run1 run1, Run2 run2) {
        DayRunner impl{detail::wrap_to_string(run1), detail::wrap_to_string(run2)};
        register_impl(day, std::move(impl));
    }
};

}  // namespace aoc
