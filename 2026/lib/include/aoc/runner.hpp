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

using run_part_t = std::function<std::string(std::string_view)>;

struct day_impl {
    run_part_t m_part_1;
    run_part_t m_part_2;
};

std::map<size_t, day_impl>& registry();

std::string run(size_t day, part_t part, const std::string& input);

void register_impl(size_t day, day_impl&& impl);

namespace detail {

template <typename Run>
auto wrap_to_string(Run run) {
    return [run = std::move(run)](std::string_view input) -> std::string {
        auto ret = run(input);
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

class register_day {
public:
    template <typename Run1, typename Run2>
    register_day(size_t day, Run1 run1, Run2 run2) {
        day_impl impl{detail::wrap_to_string(run1), detail::wrap_to_string(run2)};
        register_impl(day, std::move(impl));
    }
};

}  // namespace aoc
