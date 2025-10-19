#pragma once

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <algorithm>

namespace core {
	struct endl_t {
		friend std::ostream& operator<<(std::ostream& os, const endl_t&) {
			return os << "\033[0m\n";
		}
	};
	inline constexpr endl_t endl{};

	inline bool g_isRunning = true;
	inline int g_max_iter = 100;


	void write_mandelbrot(const int sizeX, const int sizeY);
	void write_serpinsky_triangle(const int sizeX, const int sizeY);
	void write_serpinsky_carpet(const int sizeX, const int sizeY);
	void write_julia(const int sizeX, const int sizeY, double a, double b);

	inline std::string rgb(int r, int g, int b) noexcept {
		return "\033[38;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
	}

	inline std::string calculate_color(double iter_count) noexcept {
		double t = iter_count / g_max_iter;

		int r = (int)(9 * (1 - t) * t * t * t * 255);
		int g = (int)(15 * (1 - t) * (1 - t) * t * t * 255);
		int b = (int)(8.5 * (1 - t) * (1 - t) * (1 - t) * t * 255);
		return rgb(r, g, b);
	}

	inline std::string calculate_gfx(int iter_count) {
		std::string res;
		res.reserve(25);

		res += calculate_color(iter_count);

		if (iter_count < (int)(g_max_iter * 0.25f)) {
			res += "##";
		} else if (iter_count < (int)(g_max_iter * 0.50f)) {
			res += "░░";
		} else if (iter_count < (int)(g_max_iter * 0.75f)) {
			res += "▒▒";
		} else if (iter_count < (int)(g_max_iter)) {
			res += "▓▓";
		} else {
			res += "██";
		}
		return res;
	}

	inline std::vector<std::string> split(const std::string& str) {
		std::istringstream iss(str);
		std::vector<std::string> result;
		std::string token;

		while (iss >> token) {
			result.push_back(token);
		}

		return result;
	}

	inline int string_to_number(const std::string& str) {
		if (str.empty() || !std::all_of(str.begin(), str.end(), ::isdigit)) {
			throw std::invalid_argument("Invalid argument: expected a non-empty positive numeric value. Received: " + str);
		}
		try {
			return std::max(3, std::stoi(str));
		} catch(const std::out_of_range&) {
			throw std::invalid_argument("Invalid argument: value exceeds maximum 32-bit integer (2147483647). Received: " + str);
		}
	}

	inline double string_to_double(const std::string& str) {
		if (str.empty()) {
			throw std::invalid_argument("Empty argument");
		}

		try {
			std::size_t pos;
			double res = std::stod(str, &pos);
			if (pos != str.length()) throw std::invalid_argument(NULL);
			return res;
		} catch (const std::out_of_range&) {
			throw std::invalid_argument("Invalid argument: value exceeds maximum double (~1.797e+308). Received: " + str);
		} catch (const std::invalid_argument&) {
			throw std::invalid_argument("Invalid argument: expected a non-empty double value. Received: " + str);
		}
	}

	inline void to_lower(std::string& str) {
		std::transform(
			str.begin(), str.end(), str.begin(),
			[](unsigned char c) { return std::tolower(c); }
		);
	}
}