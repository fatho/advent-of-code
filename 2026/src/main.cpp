#include <array>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "common/runner.hpp"
#include "day1.hpp"
#include "day2.hpp"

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
        std::cerr << "Failed to open input file (" << errno
                  << "): " << std::strerror(errno) << "\n";
        std::exit(EXIT_FAILURE);
    }
    std::stringstream input_str;
    input_str << input_file.rdbuf();
    if (input_file.bad()) {
        std::cerr << "I/O error while reading input file (" << errno
                  << "): " << std::strerror(errno) << "\n";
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

    std::string input;
    if (opts.run_example) {
        input = day.get().example_input();
    } else {
        input = load_input_or_die(opts);
    }

    try {
        std::chrono::high_resolution_clock clock{};
        auto begin = clock.now();
        auto result = day.get()(opts.part, input);
        auto duration = clock.now() - begin;
        std::cout << result << "\n";
        if (opts.run_example) {
            auto expected = day.get().example_output(opts.part);
            if (expected != result) {
                std::cerr << "ERROR: expected actual result " << expected
                          << "\n";
            }
        }
        std::cerr << "Took " << duration << "\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error executing solution: " << ex.what() << "\n";
        std::exit(EXIT_FAILURE);
    }
}