#include "common/parser.hpp"
#include "common/runner.hpp"
#include "common/util.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using container_id_t = int64_t;

namespace {

std::string common(const std::string& input, bool ascending) {
    // 1. Read input and build frequency map
    Tokenizer tokenizer{input};
    std::unordered_map<container_id_t, size_t> frequencies;
    while (!tokenizer.is_eof()) {
        const auto container_id{tokenizer.expect_from_chars<container_id_t>()};
        auto [it, inserted] = frequencies.try_emplace(container_id, 1);
        if (!inserted) {
            it->second += 1;
        }
        if (!tokenizer.try_char('\n')) {
            tokenizer.expect_eof();
        }
    }

    // 2. Partial sort by frequency
    std::vector<std::pair<container_id_t, size_t>> frequency_pairs{frequencies.begin(),
                                                                   frequencies.end()};

    if (frequency_pairs.size() < 3) {
        throw std::invalid_argument("not enough distinct container ids");
    }
    std::ranges::partial_sort(
        frequency_pairs, frequency_pairs.begin() + 3,
        [ascending](auto& a, auto& b) { return (a.second > b.second) ^ ascending; });

    // 3. Compute output
    const int64_t result{std::accumulate(frequency_pairs.begin(), frequency_pairs.begin() + 3, 1,
                                         [](auto acc, auto& item) { return acc * item.first; })};

    return util::to_string(result);
}

std::string run_part_1(const std::string& input) {
    return common(input, false);
}

std::string run_part_2(const std::string& input) {
    return common(input, true);
}

const runner::register_day registration{1,
                                        {run_part_1,
                                         run_part_2,
                                         {{R"example(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)example",
                                           {"186276", "193050"}}}}};

}  // namespace
