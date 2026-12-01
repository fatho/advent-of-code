#include "day1.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/parser.hpp"

using container_id_t = int64_t;

static std::string common(const std::string& input, bool ascending) {
    // 1. Read input and build frequency map
    Tokenizer tokenizer{input};
    std::unordered_map<container_id_t, size_t> frequencies;
    do {
        auto container_id{tokenizer.expect_from_chars<container_id_t>()};
        auto [it, inserted] = frequencies.try_emplace(container_id, 1);
        if (!inserted) {
            it->second += 1;
        }
    } while (tokenizer.try_char('\n') && !tokenizer.is_eof());
    tokenizer.expect_eof();

    // 2. Partial sort by frequency
    std::vector<std::pair<container_id_t, size_t>> frequency_pairs{
        frequencies.begin(), frequencies.end()};

    if (frequency_pairs.size() < 3) {
        throw std::invalid_argument("not enough distinct container ids");
    }
    std::partial_sort(frequency_pairs.begin(), frequency_pairs.begin() + 3,
                      frequency_pairs.end(), [ascending](auto& a, auto& b) {
                          return (a.second > b.second) ^ ascending;
                      });

    // 3. Compute output
    int64_t result{
        std::accumulate(frequency_pairs.begin(), frequency_pairs.begin() + 3, 1,
                        [](auto acc, auto& item) { return acc * item.first; })};
    std::stringstream out;
    out << result;
    // Implement part 1 logic here
    return std::move(out).str();
}

static std::string run_part_1(const std::string& input) {
    return common(input, false);
}

static std::string run_part_2(const std::string& input) {
    return common(input, true);
}

const day_impl day1{run_part_1, run_part_2,
                    R"example(57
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
                    "186276", "193050"};