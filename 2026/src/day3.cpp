#include "common/runner.hpp"

#include <stdexcept>
#include <string>

namespace {

std::string run_part_1([[maybe_unused]] const std::string& input) {
    throw std::invalid_argument("not implemented");
}

std::string run_part_2([[maybe_unused]] const std::string& input) {
    throw std::invalid_argument("not implemented");
}

const runner::register_day registration{3, {run_part_1, run_part_2, {}}};

}  // namespace
