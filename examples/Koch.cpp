#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
#include <cmath>
using namespace turtle;

int main()
{
	const LSystem koch{"F--F--F", {{'F', "F+F--F+F"}}, 60};
	Turtle turtle{.width = 3, .background = {12, 18, 38}};

	// From the center outwards. Each snowflake fits exactly between the notches of the next.
	double radius = 21.5;
	for (int i = 0; i < 6; ++i)
	{
		turtle.position = 0;
		turtle.heading = 30 * i;
		turtle.penDown = false;
		turtle.forward(radius);
		turtle.right(150);
		turtle.penDown = true;
		turtle.color = mix({255, 255, 255}, {60, 120, 220}, i / 5.0);

		const int level = 2 + i / 2;
		const double side = radius * std::sqrt(3);
		draw(turtle, koch, side / std::pow(3, level), level);
		radius = side;
	}
	return play(turtle, "Koch snowflake", 8);
}
