#pragma once
#include <complex>
#include <cstdint>
#include <vector>

namespace turtle
{
/// A position in steps: real() is x and imag() is y. (0, 0) is the center of the window and y points up.
using Point = std::complex<double>;

struct Color
{
	std::uint8_t r = 0, g = 0, b = 0;
	bool operator==(const Color&) const = default;
};

/// Blends two colors. The share is limited to 0, only the first color, up to 1, only the second.
Color mix(Color first, Color second, double share);

/// One move of the turtle, with the pen and heading it had. It is only visible if the pen was down.
/// A dot is a line without length.
struct Line
{
	Point from, to;
	double width;
	Color color;
	bool penDown = true;
	double heading = 0;
	bool operator==(const Line&) const = default;
};

/// Moves over the window and remembers the lines it draws. show() and play() display them.
/// - position, heading: setting them draws nothing; the heading is in degrees, counter-clockwise from east
/// - width, color, penDown: how it draws the next lines
/// - lines: every move so far, also those with the pen up; clear it to start over
struct Turtle
{
	Point position{};
	double heading = 0;
	double width = 1;
	Color color{};
	bool penDown = true;
	bool visible = true;
	Color background{255, 255, 255};
	std::vector<Line> lines{};

	void left(double degrees) { heading += degrees; }
	void right(double degrees) { heading -= degrees; }
	void lookAt(Point target);

	/// Moves to a point without turning.
	void goTo(Point target);

	void forward(double distance);

	/// Moves back to the center and turns east.
	void home();

	/// Draws a circle around the point that is radius steps to its left, or to its right if radius is negative.
	/// The extent, in degrees, draws only part of the circle; a negative one goes backwards.
	void circle(double radius, double extent = 360);

	/// Draws a filled circle around its position, even with the pen up. The size is the diameter.
	void dot(double size);

	bool operator==(const Turtle&) const = default;
};

/// Colors the lines drawn so far, from the first color at the start to the last at the end.
void fade(Turtle& turtle, const std::vector<Color>& colors);
}
