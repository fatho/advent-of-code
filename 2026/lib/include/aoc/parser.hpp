#pragma once

#include <charconv>
#include <stdexcept>
#include <string_view>
#include <system_error>

namespace aoc {

class Tokenizer {
    std::string_view str;
    std::string_view::size_type cursor{};

public:
    explicit Tokenizer(std::string_view input) : str(input) {}

    inline void expect_char(char ch) {
        if (this->cursor == str.size()) {
            throw std::invalid_argument("eof");
        }
        if (this->str.at(this->cursor) == ch) {
            this->cursor += 1;
        } else {
            throw std::invalid_argument("no match");
        }
    }

    inline bool try_char(char ch) {
        if (this->cursor < str.size() && this->str.at(this->cursor) == ch) {
            this->cursor += 1;
            return true;
        } else {
            return false;
        }
    }

    inline bool is_eof() { return this->cursor == str.size(); }

    inline void expect_eof() {
        if (!is_eof()) {
            throw std::invalid_argument("not eof");
        }
    }

    template <typename I>
    I expect_from_chars() {
        I result;
        auto [it, ec] =
            std::from_chars(this->str.data() + cursor, this->str.data() + this->str.size(), result);
        if (ec == std::errc()) {
            this->cursor = it - this->str.data();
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

}  // namespace aoc
