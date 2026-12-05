#pragma once

#include <charconv>
#include <cstddef>
#include <iterator>
#include <ranges>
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

template <typename Int>
Int parse_int(std::string_view input) {
    Int result;
    auto [it, ec] = std::from_chars(input.data(), input.data() + input.size(), result);
    if (ec == std::errc() && it == input.data() + input.size()) {
        return result;
    } else if (ec == std::errc::invalid_argument) {
        throw std::invalid_argument("invalid numeric value");
    } else if (ec == std::errc::result_out_of_range) {
        throw std::out_of_range("numeric value too big");
    } else {
        throw std::invalid_argument("unknown error");
    }
}

class SplitRange : public std::ranges::view_interface<SplitRange> {
    std::string_view m_underlying;
    char m_delim;

public:
    class SplitIter {
        std::string_view m_cur;
        std::string_view m_whole;
        size_t m_cursor{0};
        char m_delim{0};

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = std::string_view;
        using difference_type = std::ptrdiff_t;
        using pointer = const std::string_view*;
        using reference = const std::string_view&;

        SplitIter(std::string_view cur, std::string_view whole, char delim)
            : m_cur(cur), m_whole(whole), m_delim(delim) {}

        reference operator*() const {
            return m_cur;
        }
        pointer operator->() const {
            return &m_cur;
        }

        SplitIter& operator++() {
            if (m_cursor == std::string_view::npos) {
                throw std::out_of_range("cannot advance end() of split");
            }
            const auto cur_end = m_cursor + m_cur.size();
            if (cur_end < m_whole.size()) {
                // We still have more string to go, next char is the delimiter, so find next
                // delimiter after
                const auto pos = m_whole.find(m_delim, cur_end + 1);
                m_cur = m_whole.substr(cur_end + 1, pos - cur_end - 1);
                m_cursor = cur_end + 1;
            } else {
                // We are at the last element now, invalidate iterator
                m_cur = {};
                m_cursor = std::string_view::npos;
            }
            return *this;
        }

        SplitIter operator++(int) {
            SplitIter old = *this;
            ++*this;
            return old;
        }

        friend bool operator==(const SplitIter& it, std::default_sentinel_t) {
            return it.m_cursor == std::string_view::npos;
        }
        friend bool operator==(const SplitIter& a, const SplitIter& b) {
            return a.m_delim == b.m_delim && a.m_cur == b.m_cur && a.m_whole == b.m_whole
                   && a.m_cursor == b.m_cursor;
        }
    };

    SplitRange(std::string_view underlying, char delim)
        : m_underlying(underlying), m_delim(delim) {}

    [[nodiscard]] SplitIter begin() const {
        const auto first = m_underlying.find(m_delim);
        return {m_underlying.substr(0, first), m_underlying, m_delim};
    }

    [[nodiscard]] std::default_sentinel_t end() const {
        return std::default_sentinel;
    }
};

}  // namespace aoc
