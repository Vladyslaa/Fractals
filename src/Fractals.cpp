#include <array>
#include <string_view>
#include <iostream>
#include <iomanip>
#include <vector>
#include <unordered_map>
#include <functional>

#include "../include/Core.hpp"
#include "../include/Colors.hpp"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using col = colors::color;
using sty = colors::style;

static void Commands(const std::vector<std::string>&) noexcept {
    struct CommandArg {
        std::string_view name;
        std::string_view description;
    };

    struct CommandInfo {
        std::string_view name;
        std::string_view description;
        col nameColor;
        std::vector<CommandArg> args;
    };

    static const std::array<CommandInfo, 6> cmds{ {
        {"exit", "Close application", col::red, {}},
        {"commands", "Show this list of commands", col::green, {}},
        {"mandelbrot", "Generate Mandelbrot fractal", col::blue,
            { {"size_x", "Width of the image"},
              {"size_y", "Height of the image"} }
        },
        {"julia", "Generate Julia fractal", col::cyan,
            { {"size_x", "Width"},
              {"size_y", "Height"},
              {"cx", "Real part"},
              {"cy", "Imaginary part"} }
        },
        {"serpinsky", "Generate Sierpinski fractal (triangle/carpet)", col::purple,
            { {"type", "triangle | carpet"},
              {"size_x", "Width"},
              {"size_y", "Height"} }
        },
        {"maxiter", "Set maximum iteration depth for Mandelbrot/Julia calculations", col::orange,
            { {"count", "positive integer value"} }
        }
    } };

    std::size_t maxLen = 0;
    for (const auto& cmd : cmds) {
        maxLen = std::max(maxLen, cmd.name.size());
    }

    for (const auto& cmd : cmds) {
        std::cout << col::blue << "- "
            << cmd.nameColor << std::left << std::setw(static_cast<int>(maxLen))
            << cmd.name << col::none
            << col::gray << " - " << cmd.description
            << core::endl;

        if (!cmd.args.empty()) {
            for (const auto& arg : cmd.args) {
                std::cout << "    " << col::yellow << arg.name << col::none
                    << " : " << col::gray << arg.description
                    << core::endl;
            }
        }
    }
}

static void Exit(const std::vector<std::string>&) noexcept {
    std::exit(0);
}

static void Mandelbrot(const std::vector<std::string>& args) {
    if (args.size() != 2) throw std::invalid_argument("Usage: Mandelbrot <size x> <size y>");
    
    core::write_mandelbrot(core::string_to_number(args[0]), core::string_to_number(args[1]));
}

static void Julia(const std::vector<std::string>& args) {
    if (args.size() != 4) throw std::invalid_argument("Usage: Julia <size x> <size y> <cx> <xy>");

    core::write_julia(core::string_to_number(args[0]), core::string_to_number(args[1]), core::string_to_double(args[2]), core::string_to_double(args[3]));
}

static void Serpinsky(const std::vector<std::string>& args) {
    if (args.size() != 3) throw std::invalid_argument("Usage: Serpinsky <type> <size x> <size y>");

    if (args[0] == "triangle") {
        core::write_serpinsky_triangle(core::string_to_number(args[2]), core::string_to_number(args[1]));
    } else if (args[0] == "square" || args[0] == "carpet") {
        core::write_serpinsky_carpet(core::string_to_number(args[2]), core::string_to_number(args[1]));
    } else {
        throw std::invalid_argument("Invalid Sierpinski fractal type. For a list of available commands, type \"commands\".");
    }
}

static void Maxiter(const std::vector<std::string>& args) {
    if (args.size() != 1) throw std::invalid_argument("Usage: Maxiter <value>");

    core::g_max_iter = std::max(1, core::string_to_number(args[0]));
}

static std::unordered_map<std::string, std::function<void(const std::vector<std::string>&)>> commands = {
    {"commands", Commands},
    {"mandelbrot", Mandelbrot},
    {"julia", Julia},
    {"serpinsky", Serpinsky},
    {"maxiter", Maxiter},
    {"exit", Exit}
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {

        std::cout << col::gray << std::string(40, '-') << sty::curse << col::orange << "\nFractals v1.0" << sty::ncurse << col::gray << " | "
            << col::blue << "By " << col::yellow << "Vladysla\n" << col::gray << "Enter " << col::green << "\"commands\""
            << col::gray << " to view available commands\n" << col::red << sty::weak 
            << "Note: Colors require a console with ANSI escape code support." << core::endl << col::gray << std::string(40, '-') << '\n'
            << core::endl;

        while (core::g_isRunning) {
            std::cout << sty::flash << "> " << col::none;
            std::string input;
            if (!std::getline(std::cin, input)) break;

            if (std::all_of(
                input.begin(), input.end(),
                [](char c) { return std::isspace(static_cast<unsigned char>(c)); }
            )) {
                continue;
            }

            core::to_lower(input);
            std::vector<std::string> args = core::split(input);
            std::string command(args[0]);
            args.erase(args.begin());

            auto it = commands.find(command);
            if (it != commands.end()) {
                try {
                    it->second(args);
                }
                catch (const std::invalid_argument& e) {
                    std::cout << col::red << e.what() << core::endl;
                    continue;
                }
            }
            else {
                std::cerr << col::red << "Unknown command, write <Commands> for a awaible commands list.\n" << col::none;
                continue;
            }
        }

    } catch (const std::exception& e) {
        std::cerr << col::red << "Error: " << e.what() << core::endl;
        std::cin.get();

        return 1;
    } catch (...) {
        std::cerr << col::red << "Unknown error occurred" << core::endl;
        std::cin.get();

        return 1;
    }

    return 0;
}
