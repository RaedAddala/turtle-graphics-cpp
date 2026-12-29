#include "Turtle.hpp"
#include <numbers>

static constexpr double Degree = std::numbers::pi / 180;

void Turtle::lookAt(Point target)
{
	if (target != position)
		heading = std::arg(target - position) / Degree;
}

void Turtle::goTo(Point target)
{
	if (penDown && target != position)
		lines.push_back({position, target, width, color});
	position = target;
}

void Turtle::forward(double distance)
{
	goTo(position + distance * std::polar(1.0, heading * Degree));
}
