#include <turtle/Player.hpp>
#include <algorithm>
#include <cmath>
using namespace turtle;

constexpr double radius = 335;

/// Draws an arm of ice with smaller arms on both sides, then returns to its start.
static void arm(Turtle& turtle, double length)
{
	const Point start = turtle.position;
	const int joints = 6;
	for (int i = 1; i <= joints; ++i)
	{
		const double done = double(i) / joints;
		turtle.width = 1 + length / 50 * (1 - done);
		turtle.color = mix({70, 130, 230}, {245, 250, 255}, std::sqrt(length / radius));
		turtle.forward(length / joints);

		const double side = length * std::min(0.7 * done, 0.6 * (1 - done));
		if (side < 5) continue;
		for (double angle : {60, -60})
		{
			turtle.left(angle);
			arm(turtle, side);
			turtle.right(angle);
		}
	}
	turtle.position = start;
}

int main()
{
	Turtle turtle{.heading = 90, .background = {12, 18, 38}};
	for (int i = 0; i < 6; ++i)
	{
		arm(turtle, radius);
		turtle.right(60);
	}
	return play(turtle, "Snowflake", 8);
}
