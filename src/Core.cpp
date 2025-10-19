#include "../include/Core.hpp"

#include <iostream> 
#include <sstream>

namespace core {
	void write_mandelbrot(const int sizeX, const int sizeY) {
		for (int py = 0; py < sizeY; ++py) {
			std::string line;
			line.reserve(sizeX * 25);

			for (int px = 0; px < sizeX; ++px) {
				double cx = 3.0 * px / (sizeX - 1) - 2.0;
				double cy = 2.0 * py / (sizeY - 1) - 1.0;

				double zx = 0.0, zy = 0.0;
				int n = 0;

				for (; n < g_max_iter; ++n) {
					double newX = zx * zx - zy * zy + cx;
					double newY = 2 * zx * zy + cy;

					zx = newX;
					zy = newY;

					if (zx * zx + zy * zy > 4) break;
				}
				line += calculate_gfx(n);
			}
			std::cout << line << '\n';
		}
		std::cout << endl;
	}

	void write_julia(const int sizeX, const int sizeY, double cx, double cy) {
		for (int py = 0; py < sizeY; ++py) {
			std::string line;
			line.reserve(sizeX * 25);

			for (int px = 0; px < sizeX; ++px) {
				double zx = 4.0 * px / (sizeX - 1) - 2.0;
				double zy = 2.0 * py / (sizeY - 1) - 1.0;

				int n = 0;
				for (; n < g_max_iter; ++n) {
					double newX = zx * zx - zy * zy + cx;
					double newY = 2 * zx * zy + cy;

					zx = newX;
					zy = newY;

					if (zx * zx + zy * zy > 4)
						break;
				}
				line += calculate_gfx(n);
			}
			std::cout << line << '\n';
		}
		std::cout << endl;
	}

	void write_serpinsky_triangle(const int sizeX, const int sizeY) {
		for (int i = 0; i < sizeX; ++i) {
			std::string line;
			line.reserve(sizeY * 25);

			for (int j = 0; j < sizeY; ++j) {
				if (i & j) {
					line += "  ";
				} else {
					double tX = (double)i / sizeX;
					double tY = (double)j / sizeY;

					int r = (int)(tX * 255);
					int g = (int)(tY * 255);
					int b = (int)((1 - tX) * 255);

					line += rgb(r, g, b) + "██";
				}
			}
			line += '\n';
			std::cout << line;
		}
		std::cout << endl;
	}

	void write_serpinsky_carpet(const int sizeX, const int sizeY) {
		for (int i = 0; i < sizeX; ++i) {
			std::string line;
			line.reserve(sizeY * 25);

			constexpr auto is_in_carpet = [](int x, int y) -> bool {
				while (x > 0 || y > 0) {
					if (x % 3 == 1 && y % 3 == 1) return false;
					x /= 3; y /= 3;
				}
				return true;
			};

			for (int j = 0; j < sizeY; ++j) {
				if (is_in_carpet(i, j)) {
					double tX = (double)i / sizeX;
					double tY = (double)j / sizeY;

					int r = (int)(tX * 255);
					int g = (int)(tY * 255);
					int b = (int)((1 - tX) * 255);

					line += rgb(r, g, b) + "██";
				} else {
					line += "  ";
				}
			}

			line += '\n';
			std::cout << line;
		}
		std::cout << endl;
	}
}