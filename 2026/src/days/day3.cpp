#include <aoc/runner.hpp>

#include <cstddef>
#include <format>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

enum class ForestCell { Tree, Ground };

struct ForestMap {
    std::vector<ForestCell> data{};
    size_t width{};
    size_t height{};

    [[nodiscard]] ForestCell cell(size_t x, size_t y) const {
        if (x >= width || y >= height) {
            throw std::invalid_argument(std::format("forest index out of range x:{} y:{}", x, y));
        }
        return data.at(y * width + x);
    }
};

ForestMap parse(std::string_view input) {
    ForestMap map{};
    size_t last_line_start{0};
    size_t cursor{0};
    while (cursor < input.size()) {
        if (cursor == last_line_start) {
            map.height += 1;
        }
        char ch = input.at(cursor);
        switch (ch) {
        case '.':
            map.data.push_back(ForestCell::Ground);
            break;
        case '#':
            map.data.push_back(ForestCell::Tree);
            break;
        case '\n':
            if (last_line_start == 0) {
                map.width = cursor;
            } else {
                if (cursor - last_line_start != map.width) {
                    throw std::invalid_argument(
                        std::format(
                            "map unevenly sized {} != {} at position {}",
                            map.width,
                            cursor - last_line_start,
                            cursor
                        )
                    );
                }
            }
            last_line_start = cursor + 1;
            break;
        default:
            throw std::invalid_argument(std::format("invalid char in input {}", ch));
        }
        ++cursor;
    }
    return map;
}

size_t run_part_1(std::string_view input) {
    const auto map = parse(input);

    size_t num_squares{0};
    for (size_t left = 0; left < map.width - 1; ++left) {
        for (size_t top = 0; top < map.height - 1; ++top) {
            // Only bother checking the square if we have at least one corner
            if (map.cell(left, top) != ForestCell::Tree) {
                continue;
            }
            for (size_t square_size = 1;
                left + square_size < map.width && top + square_size < map.height;
                ++square_size) {
                if (map.cell(left + square_size, top) == ForestCell::Tree
                    && map.cell(left, top + square_size) == ForestCell::Tree
                    && map.cell(left + square_size, top + square_size) == ForestCell::Tree) {
                    num_squares += 1;
                }
            }
        }
    }

    return num_squares;
}

size_t run_part_2(std::string_view input) {
    const auto map = parse(input);

    size_t num_squares{0};
    for (size_t left = 0; left < map.width - 1; ++left) {
        for (size_t top = 0; top < map.height - 1; ++top) {
            // Only bother checking the square if we have at least one corner
            if (map.cell(left, top) != ForestCell::Tree) {
                continue;
            }
            // Check all integer vectors in a 90 degree range towards the "top right" corner
            for (size_t square_x = 1; left + square_x < map.width && top + square_x < map.height;
                ++square_x) {
                for (size_t square_y = 0;
                    left >= square_y && top + square_x + square_y < map.height;
                    ++square_y) {
                    // Finally check the square defined by the top-left corner and the vector
                    if (map.cell(left + square_x, top + square_y) == ForestCell::Tree
                        && map.cell(left + square_x - square_y, top + square_x + square_y)
                               == ForestCell::Tree
                        && map.cell(left - square_y, top + square_x) == ForestCell::Tree) {
                        num_squares += 1;
                    }
                }
            }
        }
    }

    return num_squares;
}

const aoc::RegisterDay registration{3, run_part_1, run_part_2};

}  // namespace
