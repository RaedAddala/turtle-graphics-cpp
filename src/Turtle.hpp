#pragma once
#include <complex>
#include <cstdint>
#include <vector>

using Point = std::complex<double>; // real() is x, imag() is y; (0, 0) is the center and y points up

struct Color
{
	std::uint8_t r = 0, g = 0, b = 0;
};

struct Line
{
	Point from, to;
	double width;
	Color color;
};

struct Turtle
{
	Point position{};
	double heading = 0; // degrees, counter-clockwise from east
	double width = 1;
	Color color{};
	bool penDown = true;
	std::vector<Line> lines{};

	void left(double degrees) { heading += degrees; }
	void right(double degrees) { heading -= degrees; }
	void lookAt(Point target);
	void goTo(Point target);
	void forward(double distance);
};
