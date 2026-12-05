#include "aoc/terminal.hpp"

#include <aoc/cli.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <format>
#include <iostream>
#include <ostream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace aoc {

namespace {
struct Indented {
    std::string_view indent;
    std::string_view text;
};

std::ostream& operator<<(std::ostream& os, const Indented& ind) {
    size_t pos{0};
    while (pos < ind.text.size()) {
        const auto line_end = ind.text.find('\n', pos);
        os << ind.indent << ind.text.substr(pos, line_end);
        pos = line_end;
    }
    return os;
}

struct PrintHeader {
    const CliDef* def;
};

std::ostream& operator<<(std::ostream& out, const PrintHeader& hdr) {
    out << hdr.def->prog_name << " " << hdr.def->prog_version << "\n";
    out << hdr.def->prog_description << "\n\n";
    return out;
}

struct PrintUsage {
    const CliDef* def;
};

std::ostream& operator<<(std::ostream& out, const PrintUsage& usage) {
    auto& def = *usage.def;
    out << def.if_color(AnsiColor::BoldWhite);
    out << "USAGE:" << def.if_color(AnsiColor::Reset) << "\n    " << def.prog_name;
    if (def.options.end() != std::ranges::find_if(def.options, [](const auto& opt) {
        return opt.default_value.has_value();
    })) {
        out << " [OPTIONS]";
    }
    for (auto& opt : def.options) {
        if (!opt.default_value.has_value()) {
            out << " " << def.if_color(AnsiColor::Yellow) << opt.long_opt
                << def.if_color(AnsiColor::Blue) << " <" << opt.metavar << ">"
                << def.if_color(AnsiColor::Reset);
        }
    }
    return out;
}

struct PrintDetailedHelp {
    const CliDef* def;
};

std::ostream& operator<<(std::ostream& out, const PrintDetailedHelp& usage) {
    auto& def = *usage.def;
    out << def.if_color(AnsiColor::BoldWhite);
    out << "\nOPTIONS:\n";
    out << def.if_color(AnsiColor::Reset);
    out << "    " << def.if_color(AnsiColor::Green) << "--help" << def.if_color(AnsiColor::Reset)
        << "\n";
    out << "        Print this help text.\n";
    out << "    " << def.if_color(AnsiColor::Green) << "--version" << def.if_color(AnsiColor::Reset)
        << "\n";
    out << "        Print the program version.\n";
    for (auto& opt : def.options) {
        out << "    ";
        if (opt.short_opt.has_value()) {
            out << def.if_color(AnsiColor::Yellow) << opt.short_opt.value()
                << def.if_color(AnsiColor::Reset) << ", ";
        }
        out << def.if_color(AnsiColor::Yellow) << opt.long_opt << def.if_color(AnsiColor::Blue)
            << " <" << opt.metavar << ">" << def.if_color(AnsiColor::Reset) << "\n";

        if (opt.default_value.has_value()) {
            out << "        " << "[default: " << def.if_color(AnsiColor::Blue)
                << opt.default_value.value() << def.if_color(AnsiColor::Reset) << "]" << "\n";
        }

        if (!opt.description.empty()) {
            out << Indented{.indent = "        ", .text = opt.description} << "\n";
        }
    }
    return out;
}
struct PrintShortHelp {
    const CliDef* def;
};

std::ostream& operator<<(std::ostream& out, const PrintShortHelp& usage) {
    auto& def = *usage.def;
    out << "For more information see " << def.if_color(AnsiColor::Green) << "--help"
        << def.if_color(AnsiColor::Reset) << ".\n";
    return out;
}

template <typename... Args>
void die_with_help(const CliDef& def, std::format_string<Args...> fmt, Args&&... args) {
    std::cout << def.if_color(AnsiColor::BoldRed) << "error: " << def.if_color(AnsiColor::Reset);
    std::cout << std::format(fmt, std::forward<Args>(args)...) << "\n\n";

    std::cout << PrintUsage{&def};
    std::cout << "\n\n";
    std::cout << PrintShortHelp{&def};
    std::exit(EXIT_FAILURE);
}

}  // namespace

std::ostream& operator<<(std::ostream& out, const CliDef& def) {
    // TODO: display mandatory args here? or via second parameter?
    out << PrintHeader{&def};
    out << PrintUsage{&def};
    out << "\n";
    out << PrintDetailedHelp{&def};
    return out;
}

std::string_view CliDef::if_color(AnsiColor color) const {
    if (colors) {
        return ansi_color_sequence(color);
    } else {
        return "";
    }
}

void CliDef::parse_or_die(int argc, char* argv[]) const {  // NOLINT
    const std::vector<std::string_view> args(argv + 1, argv + argc);
    return this->parse_or_die(args);
}

void CliDef::parse_or_die(const std::span<const std::string_view> args) const {
    // Handle special options --help/--version
    const auto special_arg = std::ranges::find_if(args, [](auto& arg) {
        return arg == "--help" || arg == "--version" || arg == "--";
    });
    if (special_arg != args.end()) {
        if (*special_arg == "--help") {
            std::cout << *this << "\n";
            std::exit(EXIT_SUCCESS);
        } else if (*special_arg == "--version") {
            std::cout << prog_version << "\n";
            std::exit(EXIT_SUCCESS);
        }
    }

    // Keep track of how often we saw each option
    std::vector<size_t> opt_counts(options.size(), 0);

    // First, parse options
    auto it = args.begin();
    while (it != args.end()) {
        // Marker that no options follow
        if (*it == "--") {
            break;
        }
        // Match with options
        const auto opt = std::ranges::find_if(options, [&it](const auto& opt) {
            return opt.long_opt == *it || opt.short_opt == *it;
        });
        auto opt_color =
            std::format("{}{}{}", if_color(AnsiColor::Yellow), *it, if_color(AnsiColor::Reset));
        if (opt == options.end()) {
            die_with_help(*this, "encountered unknown option {}", opt_color);
        }
        if (opt_counts.at(opt - options.begin()) > 0) {
            // TODO: explicitly support multi-options eventually
            die_with_help(*this, "duplicate option {}", opt_color);
        }
        // Parse value
        ++it;
        if (it == args.end()) {
            die_with_help(*this, "missing value for option {}", opt_color);
        }
        auto val_color =
            std::format("{}{}{}", if_color(AnsiColor::Blue), *it, if_color(AnsiColor::Reset));
        if (!opt->target(*it)) {
            die_with_help(*this, "invalid value for option {}: {}", opt_color, val_color);
        }
        opt_counts.at(opt - options.begin()) += 1;
        ++it;
    }

    // Fill default values/raise error for required options
    for (auto& opt : options) {
        if (opt_counts.at(&opt - options.data()) == 0) {
            if (opt.default_value.has_value()) {
                if (!opt.target(opt.default_value.value())) {
                    die_with_help(
                        *this,
                        "invalid default value for option {}: {}",
                        opt.long_opt,
                        opt.default_value.value()
                    );
                }
            } else {
                die_with_help(*this, "missing required option {}", opt.long_opt);
            }
        }
    }

    // TODO: then parse arguments
}

}  // namespace aoc
