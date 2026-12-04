#include <aoc/runner.hpp>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

bool merge_into(std::string& instr, std::string_view segment) {
    if (segment.size() > instr.size()) {
        throw std::invalid_argument("segment should be smaller or equal in length to instructions");
    }
    for (auto&& [ich, sch] : std::views::zip(instr, segment)) {
        if (ich == '?') {
            // Specialize wildcard in instruction
            ich = sch;
        } else if (sch != '?' && ich != sch) {
            // Found a conflict
            return false;
        }
    }
    // Successfully merged
    return true;
}

bool check_for_size(std::string_view barcode, size_t target_size) {
    std::string first_segment{barcode.substr(0, target_size)};
    size_t segment_start{target_size};
    while (segment_start < barcode.size()) {
        const auto next_segment = barcode.substr(segment_start, target_size);
        const auto ok = merge_into(first_segment, next_segment);
        if (!ok) {
            return false;
        }
        segment_start += target_size;
    }
    return true;
}

size_t print_barcode(std::string_view barcode) {
    if (barcode.size() == 0) {
        return 0;
    }

    for (size_t target_size = 1; target_size <= barcode.size(); ++target_size) {
        if (check_for_size(barcode, target_size)) {
            return target_size;
        }
    }

    throw std::runtime_error("unreachable: the barcode itself should always match");
}

size_t run_part_1(std::string_view input) {
    std::vector<std::string_view> barcodes{};
    size_t cursor = 0;
    while (cursor < input.size()) {
        const auto line_end = input.find('\n', cursor);
        barcodes.push_back(input.substr(cursor, line_end - cursor));
        if (line_end == std::string_view::npos) {
            break;
        }
        cursor = line_end + 1;
    }
    return std::ranges::fold_left(barcodes, 0, [](auto acc, auto barcode) {
        return acc + print_barcode(barcode);
    });
}

size_t run_part_2(std::string_view input) {
    std::string cleansed{};
    std::ranges::copy(
        std::ranges::views::filter(input, [](char ch) { return ch != '\n'; }),
        std::back_inserter(cleansed)
    );
    return print_barcode(cleansed);
}

const aoc::RegisterDay registration{4, run_part_1, run_part_2};

}  // namespace
