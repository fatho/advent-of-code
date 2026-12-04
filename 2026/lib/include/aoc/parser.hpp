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

class SplitRange : public std::ranges::view_interface<SplitRange> {
    std::string_view m_underlying;
    char m_delim;

public:
    class SplitIter {
        std::string_view m_cur;
        std::string_view m_rest;
        char m_delim{0};

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = std::string_view;
        using difference_type = std::ptrdiff_t;
        using pointer = const std::string_view*;
        using reference = const std::string_view&;

        SplitIter(std::string_view cur, std::string_view rest, char delim)
            : m_cur(cur), m_rest(rest), m_delim(delim) {}

        reference operator*() const {
            return m_cur;
        }
        pointer operator->() const {
            return &m_cur;
        }

        SplitIter& operator++() {
            const auto pos = m_rest.find(m_delim);
            m_cur = m_rest.substr(0, pos);
            if (pos == std::string_view::npos) {
                m_rest = std::string_view{};
            } else {
                m_rest = m_rest.substr(pos + 1);
            }
            return *this;
        }

        SplitIter operator++(int) {
            SplitIter old = *this;
            ++*this;
            return old;
        }

        friend bool operator==(const SplitIter& it, std::default_sentinel_t) {
            return it.m_rest.empty() && it.m_cur.empty();
        }
        friend bool operator==(const SplitIter& a, const SplitIter& b) {
            return a.m_delim == b.m_delim && a.m_cur == b.m_cur && a.m_rest == b.m_rest;
        }
    };

    SplitRange(std::string_view underlying, char delim)
        : m_underlying(underlying), m_delim(delim) {}

    [[nodiscard]] SplitIter begin() const {
        const auto first = m_underlying.find(m_delim);
        const auto rest =
            first != std::string_view::npos ? m_underlying.substr(first + 1) : std::string_view{};
        return {m_underlying.substr(0, first), rest, m_delim};
    }

    [[nodiscard]] std::default_sentinel_t end() const {
        return std::default_sentinel;
    }
};

}  // namespace aoc
