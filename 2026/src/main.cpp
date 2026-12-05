#include "aoc/cli.hpp"

#include <aoc/runner.hpp>
#include <aoc/terminal.hpp>

#include <array>
#include <cerrno>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <ratio>
#include <sstream>
#include <string>
#include <utility>

namespace {

struct Options {
    int day;
    int part;
    int repeat;
};

std::string load_input_or_die(const Options& opts) {
    const std::filesystem::path input_path{std::format("inputs/day{}.txt", opts.day)};

    std::cerr << "Loading input from " << input_path << "\n";

    const std::ifstream input_file{input_path, std::ios::binary};
    if (!input_file) {
        std::cerr << AnsiColor::Red << "Failed to open input file (" << errno
                  << "): " << std::strerror(errno) << AnsiColor::Reset << "\n";
        std::exit(EXIT_FAILURE);
    }
    std::stringstream input_str;
    input_str << input_file.rdbuf();
    if (input_file.bad()) {
        std::cerr << AnsiColor::Red << "I/O error while reading input file (" << errno
                  << "): " << std::strerror(errno) << AnsiColor::Reset << "\n";
        std::exit(EXIT_FAILURE);
    }
    return std::move(input_str).str();
}

template <typename Rep, typename Period>
std::string duration_to_human_readable_string(std::chrono::duration<Rep, Period> duration) {
    using duration_double = std::chrono::duration<double, std::nano>;
    const auto nanos = std::chrono::duration_cast<duration_double>(duration).count();

    const std::array<std::pair<double, std::string>, 3> scales{{
        {1e9, "s"},
        {1e6, "ms"},
        {1e3, "µs"},
    }};

    for (auto&& [scale, unit] : scales) {
        if (nanos >= scale) {
            return std::format("{:.3f}{}", nanos / scale, unit);
        }
    }
    return std::format("{}ns", nanos);
}

}  // namespace

int main(int argc, char* argv[]) {
    Options options{};
    const aoc::CliDef argparse{
        .prog_name = "aoc",
        .prog_version = "0.1",
        .prog_description = "Solution runner for Advent of Code 2026",
        .options = {
            aoc::OptionDef{
                .long_opt = "--day",
                .metavar = "day",
                .description = "Select a day to run (1-12).",
                .target = aoc::mk_int_arg(
                    options.day, [](auto day) { return aoc::registry().contains(day); }
                ),
            },
            aoc::OptionDef{
                .long_opt = "--part",
                .metavar = "part",
                .description = "Select a part to run (1 or 2).",
                .target =
                    aoc::mk_int_arg(options.part, [](auto part) { return part == 1 || part == 2; }),
            },
            aoc::OptionDef{
                .long_opt = "--repeat",
                .metavar = "count",
                .description = "Run solver <count> times - useful for profiling.",
                .default_value = "1",
                .target = aoc::mk_int_arg(options.repeat, [](auto repeat) { return repeat >= 1; }),
            },
        },
    };
    ;

    argparse.parse_or_die(argc, argv);

    try {
        const std::string real_input = load_input_or_die(options);
        const auto begin = std::chrono::high_resolution_clock::now();
        int counter = options.repeat;
        std::string result;
        while (counter--) {
            result = aoc::run(options.day, options.part, real_input);
        }
        const auto duration = std::chrono::high_resolution_clock::now() - begin;
        std::cout << result << "\n";
        std::cerr << "Took " << duration_to_human_readable_string(duration) << "\n";
        if (options.repeat > 1) {
            std::cerr << "Per iteration: "
                      << duration_to_human_readable_string(duration / options.repeat) << "\n";
        }
    } catch (const std::exception& ex) {
        std::cerr << AnsiColor::Red << "Error executing solution: " << ex.what() << AnsiColor::Reset
                  << "\n";
        std::exit(EXIT_FAILURE);
    }
}
