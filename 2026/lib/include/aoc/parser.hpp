#pragma once

#include <charconv>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <system_error>

namespace aoc {

class Tokenizer {
    std::string_view m_str;
    std::string_view::size_type m_cursor{};

public:
    explicit Tokenizer(std::string_view input) : m_str(input) {}

    inline void expect_char(char ch) {
        if (this->m_cursor == m_str.size()) {
            throw std::invalid_argument("eof");
        }
        if (this->m_str.at(this->m_cursor) == ch) {
            this->m_cursor += 1;
        } else {
            throw std::invalid_argument("no match");
        }
    }

    inline bool try_char(char ch) {
        if (this->m_cursor < m_str.size() && this->m_str.at(this->m_cursor) == ch) {
            this->m_cursor += 1;
            return true;
        } else {
            return false;
        }
    }

    inline bool is_eof() {
        return this->m_cursor == m_str.size();
    }

    inline void expect_eof() {
        if (!is_eof()) {
            throw std::invalid_argument("not eof");
        }
    }

    template <typename I>
    I expect_from_chars() {
        I result;
        auto [it, ec] = std::from_chars(
            this->m_str.data() + m_cursor, this->m_str.data() + this->m_str.size(), result
        );
        if (ec == std::errc()) {
            this->m_cursor = it - this->m_str.data();
            return result;
        } else if (ec == std::errc::invalid_argument) {
            throw std::invalid_argument("invalid numeric value");
        } else if (ec == std::errc::result_out_of_range) {
            throw std::out_of_range("numeric value too big");
        } else {
            throw std::invalid_argument("unknown error");
        }
    }
};

template <typename OIter>
void split_string_view(std::string_view input, char delim, OIter output) {
    size_t cursor = 0;
    while (cursor < input.size()) {
        const auto part_end = input.find(delim, cursor);
        *output++ = input.substr(cursor, part_end - cursor);
        if (part_end == std::string_view::npos) {
            break;
        }
        cursor = part_end + 1;
    }
}

}  // namespace aoc
