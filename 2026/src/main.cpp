#include <aoc/runner.hpp>
#include <aoc/terminal.hpp>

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
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace {

struct Options {
    size_t day;
    aoc::part_t part;
};

template <typename T>
T parse_str(std::string_view text) {
    T value{};
    const auto [end, ec] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (ec != std::errc{} || end != text.data() + text.size()) {
        throw std::invalid_argument(std::format("not a number: '{}'", text));
    }
    return value;
}

Options parse_options(const std::vector<std::string_view>& args) {
    if (args.size() != 2) {
        throw std::invalid_argument("wrong number of arguments");
    }
    const auto day = parse_str<unsigned int>(args.at(0));
    if (!aoc::registry().contains(day)) {
        throw std::invalid_argument("invalid day number");
    }
    const auto part_num = parse_str<int>(args.at(1));
    aoc::part_t part{};
    if (part_num == 1) {
        part = aoc::part_t::one;
    } else if (part_num == 2) {
        part = aoc::part_t::two;
    } else {
        throw std::invalid_argument("invalid part number");
    }

    const Options opts{.day = day, .part = part};
    return opts;
}

std::string load_input_or_die(const Options& opts) {
    const std::filesystem::path input_path{std::format("inputs/day{}.txt", opts.day)};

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
        std::cerr << tcol::RED << "I/O error while reading input file (" << errno
                  << "): " << std::strerror(errno) << tcol::RESET << "\n";
        std::exit(EXIT_FAILURE);
    }
    return std::move(input_str).str();
}

}  // namespace

int main(int argc, char* argv[]) {
    const std::vector<std::string_view> args(argv + 1, argv + argc);

    Options opts{};
    try {
        opts = parse_options(args);
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << "\n";
        std::cerr << "Usage: aoc2026 <DAY> <PART>" << "\n";
        std::exit(EXIT_FAILURE);
    }

    try {
        const std::string real_input = load_input_or_die(opts);
        const auto begin = std::chrono::high_resolution_clock::now();
        const auto result = aoc::run(opts.day, opts.part, real_input);
        const auto duration = std::chrono::high_resolution_clock::now() - begin;
        std::cout << result << "\n";
        std::cerr << "Took " << duration << "\n";
    } catch (const std::exception& ex) {
        std::cerr << tcol::RED << "Error executing solution: " << ex.what() << tcol::RESET << "\n";
        std::exit(EXIT_FAILURE);
    }
}
