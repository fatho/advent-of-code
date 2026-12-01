#include "day1.hpp"
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <utility>
#include <vector>

const std::string example_input_1{R"example(57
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
)example"};

using container_id_t = int64_t;

std::string common(const std::string& input, bool ascending) {
    size_t cursor = 0;
    std::vector<container_id_t> container_ids;
    while (cursor < input.size()) {
        auto line_end = input.find('\n', cursor);
        if (line_end == std::string::npos || line_end == cursor) {
            break;
        }

        container_id_t container_id;
        auto [consumed, err] = std::from_chars(
            input.data() + cursor, input.data() + line_end, container_id);
        if (err == std::errc() && consumed == input.data() + line_end) {
            container_ids.push_back(container_id);
        } else {
            std::cerr << "Invalid input\n";
        }
        cursor = line_end + 1;
    }
    std::unordered_map<container_id_t, size_t> frequencies;
    for (auto& id : container_ids) {
        auto [it, inserted] = frequencies.try_emplace(id, 1);
        if (!inserted) {
            it->second += 1;
        }
    }
    std::vector<std::pair<container_id_t, size_t>> frequency_pairs{
        frequencies.begin(), frequencies.end()};
    std::sort(frequency_pairs.begin(), frequency_pairs.end(),
              [ascending](auto& a, auto& b) {
                  return (a.second > b.second) ^ ascending;
              });

    if (frequency_pairs.size() < 3) {
        throw std::invalid_argument("not enough distinct container ids");
    }
    int64_t result{
        std::accumulate(frequency_pairs.begin(), frequency_pairs.begin() + 3, 1,
                        [](auto acc, auto& item) { return acc * item.first; })};
    std::stringstream out;
    out << result;
    // Implement part 1 logic here
    return std::move(out).str();
}

std::string run_part_1(const std::string& input) {
    return common(input, false);
}

std::string run_part_2(const std::string& input) {
    return common(input, true);
}

const day_impl day1{run_part_1, run_part_2};