#pragma once

#include <sstream>
#include <string>
#include <utility>

namespace util {

template <typename T>
std::string to_string(T val) {
    std::stringstream out{};
    out << std::move(val);
    return std::move(out).str();
}

}  // namespace util
