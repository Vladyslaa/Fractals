#pragma once

#include <string>
#include <string_view>

namespace colors {
    enum class color : uint8_t {
        none,
        black,
        red,
        green,
        yellow,
        blue,
        purple,
        cyan,
        white,
        gray,
        orange
    };

    enum class style : uint8_t {
        none,
        fat,
        weak,
        curse,
        underlined,
        flash,
        ncurse
    };

    constexpr std::string_view to_code(color c) {
        switch (c) {
        default:
        case color::none: return "\033[0m";
        case color::black: return "\033[30m";
        case color::red: return "\033[31m";
        case color::green: return "\033[32m";
        case color::yellow: return "\033[33m";
        case color::blue: return "\033[34m";
        case color::purple: return "\033[35m";
        case color::cyan: return "\033[36m";
        case color::white: return "\033[37m";
        case color::gray: return "\033[38;5;245m";
        case color::orange: return "\033[38;5;208m";
        }
    }

    constexpr std::string_view to_code(style s) {
        switch (s) {
        default:
        case style::none: return "\033[22m";
        case style::fat: return "\033[1m";
        case style::weak: return "\033[2m";
        case style::curse: return "\033[3m";
        case style::ncurse: return "\033[23m";
        case style::underlined: return "\033[4m";
        case style::flash: return "\033[5m";
        }
    }

    inline std::ostream& operator<<(std::ostream& os, color c) {
        return os << to_code(c);
    }

    inline std::ostream& operator<<(std::ostream& os, style s) {
        return os << to_code(s);
    }

    inline std::string operator+(const std::string& lhs, const color& col) {
        return lhs + std::string(to_code(col));
    }

    inline std::string operator+(const color& col, const std::string& rhs) {
        return std::string(to_code(col)) + rhs;
    }

    inline std::string operator+(const std::string& lhs, const style& stl) {
        return lhs + std::string(to_code(stl));
    }

    inline std::string operator+(const style& stl, const std::string& rhs) {
        return std::string(to_code(stl)) + rhs;
    }

    inline std::string operator+(const style& stl, const color& col) {
        return std::string(to_code(stl)) + std::string(to_code(col));
    }

    inline std::string operator+(const color& col, const style& stl) {
        return std::string(to_code(col)) + std::string(to_code(stl));
    }

    inline std::string operator+(const color& col1, const color& col2) {
        return std::string(to_code(col1)) + std::string(to_code(col2));
    }

    inline std::string operator+(const style& stl1, const style& stl2) {
        return std::string(to_code(stl1)) + std::string(to_code(stl2));
    }
}