#include "common/runner.hpp"
#include "common/terminal.hpp"
#include "day1.hpp"
#include "day2.hpp"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

std::array<std::reference_wrapper<const day_impl>, 2> days{day1, day2};

struct options {
    unsigned int day_index;
    part_t part;
    bool run_example;
};

options parse_options(int argc, char* argv[]) {
    if (argc < 3 || argc > 4) {
        throw std::invalid_argument("wrong number of arguments");
    }
    unsigned int day = std::stoul(argv[1]);
    if (day < 1 || day > days.size()) {
        throw std::invalid_argument("invalid day number");
    }
    int part_num = std::stoi(argv[2]);
    part_t part;
    if (part_num == 1) {
        part = part_t::one;
    } else if (part_num == 2) {
        part = part_t::two;
    } else {
        throw std::invalid_argument("invalid part number");
    }

    bool run_example = false;
    if (argc >= 4) {
        if (std::strcmp(argv[3], "example") == 0) {
            run_example = true;
        }
    }

    options opts{day - 1, part, run_example};
    return opts;
}

std::string load_input_or_die(const options& opts) {
    std::filesystem::path input_path{
        std::format("inputs/day{}.txt", opts.day_index + 1)};

    std::cerr << "Loading input from " << input_path << "\n";

    std::ifstream input_file{input_path, std::ios::binary};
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

int main(int argc, char* argv[]) {
    options opts;
    try {
        opts = parse_options(argc, argv);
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
            auto check_part = [&example, &day](part_t part) {
                try {
                    const auto& expected = part == part_t::one
                                               ? example.second.first
                                               : example.second.second;
                    auto actual = day.get()(part, example.first);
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
            std::string real_input = load_input_or_die(opts);
            std::chrono::high_resolution_clock clock{};
            auto begin = clock.now();
            auto result = day.get()(opts.part, real_input);
            auto duration = clock.now() - begin;
            std::cout << result << "\n";
            std::cerr << "Took " << duration << "\n";
        } catch (const std::exception& ex) {
            std::cerr << tcol::RED << "Error executing solution: " << ex.what()
                      << tcol::RESET << "\n";
            std::exit(EXIT_FAILURE);
        }
    }
}
