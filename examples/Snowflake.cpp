#include "Fractal.hpp"
#include "Player.hpp"
#include <cmath>

int main()
{
	Turtle turtle{.width = 2.5, .background = {12, 18, 38}};
	const Color colors[] = {{255, 255, 255}, {215, 240, 255}, {165, 215, 250},
	                        {115, 180, 240}, {75, 140, 220},  {50, 100, 185}};

	// Koch snowflakes from the center outwards. Each one fits exactly between the notches of the next.
	double radius = 21.5;
	for (int i = 0; i < 6; ++i)
	{
		turtle.color = colors[i];
		turtle.penDown = false;
		turtle.home();
		turtle.left(30 * i);
		turtle.forward(radius);
		turtle.right(150);
		turtle.penDown = true;
		for (int side = 0; side < 3; ++side)
		{
			fractal(turtle, radius * std::sqrt(3), {0, 60, -120, 60}, 2 + i / 2);
			turtle.right(120);
		}
		radius *= std::sqrt(3);
	}
	return play(turtle, "Koch snowflake", 8);
}
