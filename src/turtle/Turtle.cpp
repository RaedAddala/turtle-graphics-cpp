#include <turtle/Turtle.hpp>
#include <algorithm>
#include <cmath>
#include <numbers>

namespace turtle
{
static constexpr double Degree = std::numbers::pi / 180;

Color mix(Color first, Color second, double share)
{
	share = share > 0 ? std::min(share, 1.0) : 0;
	const auto blend = [share](double a, double b) { return std::uint8_t(std::lround(std::lerp(a, b, share))); };
	return {blend(first.r, second.r), blend(first.g, second.g), blend(first.b, second.b)};
}

void Turtle::lookAt(Point target)
{
	if (target != position) heading = std::arg(target - position) / Degree;
}

void Turtle::goTo(Point target)
{
	if (target != position) lines.push_back({position, target, width, color, penDown, heading});
	position = target;
}

void Turtle::forward(double distance)
{
	goTo(position + distance * std::exp(Point(0, heading * Degree)));
}

void Turtle::home()
{
	goTo({0, 0});
	heading = 0;
}

void Turtle::circle(double radius, double extent)
{
	// Enough straight pieces to stay within 0.1 steps of the real circle.
	const int pieces = 1 + int(std::min(1e6, std::abs(extent) / 360 * (12 + 7 * std::sqrt(std::abs(radius)))));
	const double turn = (radius < 0 ? -extent : extent) / pieces;
	const double length = 2 * radius * std::sin(turn / 2 * Degree);
	for (int i = 0; i < pieces; ++i)
	{
		left(turn / 2);
		forward(length);
		left(turn / 2);
	}
}

void Turtle::dot(double size)
{
	lines.push_back({position, position, size, color});
}

void fade(Turtle& turtle, const std::vector<Color>& colors)
{
	if (colors.empty()) return;
	for (std::size_t i = 0; i < turtle.lines.size(); ++i)
	{
		const double place = double(i) / double(turtle.lines.size()) * double(colors.size() - 1);
		const auto first = std::size_t(place);
		const std::size_t second = std::min(first + 1, colors.size() - 1);
		turtle.lines[i].color = mix(colors[first], colors[second], place - double(first));
	}
}
}
