#include "common/runner.hpp"
#include "common/terminal.hpp"
#include "day1.hpp"
#include "day2.hpp"

#include <array>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

const std::array<std::reference_wrapper<const day_impl>, 2> days{day1, day2};

namespace {

struct options {
    unsigned int day_index;
    part_t part;
    bool run_example;
};

template <typename T>
T parse_str(std::string_view text) {
    T value{};
    const auto [end, ec] =
        std::from_chars(text.data(), text.data() + text.size(), value);
    if (ec != std::errc{} || end != text.data() + text.size()) {
        throw std::invalid_argument(std::format("not a number: '{}'", text));
    }
    return value;
}

options parse_options(const std::vector<std::string_view>& args) {
    if (args.size() < 2 || args.size() > 4) {
        throw std::invalid_argument("wrong number of arguments");
    }
    const auto day = parse_str<unsigned int>(args.at(0));
    if (day < 1 || day > days.size()) {
        throw std::invalid_argument("invalid day number");
    }
    const auto part_num = parse_str<int>(args.at(1));
    part_t part{};
    if (part_num == 1) {
        part = part_t::one;
    } else if (part_num == 2) {
        part = part_t::two;
    } else {
        throw std::invalid_argument("invalid part number");
    }

    bool run_example = false;
    if (args.size() >= 3) {
        if (args.at(2) == "example") {
            run_example = true;
        }
    }

    const options opts{
        .day_index = day - 1, .part = part, .run_example = run_example};
    return opts;
}

std::string load_input_or_die(const options& opts) {
    const std::filesystem::path input_path{
        std::format("inputs/day{}.txt", opts.day_index + 1)};

    std::cerr << "Loading input from " << input_path << "\n";

    const std::ifstream input_file{input_path, std::ios::binary};
    if (!input_file) {
        std::cerr << tcol::RED << "Failed to open input file (" << errno
                  << "): " << std::strerror(errno) << tcol::RESET << "\n";
        std::exit(EXIT_FAILURE);
    }
    std::stringstream input_str;
    input_str << input_file.rdbuf();
    if (input_file.bad()) {
        std::cerr << tcol::RED << "I/O error while reading input file ("
                  << errno << "): " << std::strerror(errno) << tcol::RESET
                  << "\n";
        std::exit(EXIT_FAILURE);
    }
    return std::move(input_str).str();
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string_view> args(argv + 1, argv + argc);

    options opts{};
    try {
        opts = parse_options(args);
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << "\n";
        std::cerr << "Usage: aoc2026 <DAY> <PART>" << "\n";
        std::exit(EXIT_FAILURE);
    }

    auto day = days.at(opts.day_index);

    if (opts.run_example) {
        std::cerr << "Running " << day.get().examples().size() << " examples\n";
        std::cerr << "Example#   Part 1   Part 2\n";
        size_t row{0};
        for (auto& example : day.get().examples()) {
            ++row;
            const auto check_part = [&example, &day](part_t part) {
                try {
                    const auto& expected = part == part_t::one
                                               ? example.second.first
                                               : example.second.second;
                    const auto actual = day.get()(part, example.first);
                    if (expected.has_value()) {
                        if (actual == expected.value()) {
                            return "OK";
                        } else {
                            return "WRONG";
                        }
                    } else {
                        return "IND";
                    }
                } catch (const std::exception& ex) {
                    return "ERR";
                }
            };
            std::cerr << std::setw(8) << row << "   " << std::setw(6)
                      << check_part(part_t::one) << "   " << std::setw(6)
                      << check_part(part_t::two) << "\n";
        }
    } else {
        try {
            const std::string real_input = load_input_or_die(opts);
            const auto begin = std::chrono::high_resolution_clock::now();
            const auto result = day.get()(opts.part, real_input);
            const auto duration =
                std::chrono::high_resolution_clock::now() - begin;
            std::cout << result << "\n";
            std::cerr << "Took " << duration << "\n";
        } catch (const std::exception& ex) {
            std::cerr << tcol::RED << "Error executing solution: " << ex.what()
                      << tcol::RESET << "\n";
            std::exit(EXIT_FAILURE);
        }
    }
}
