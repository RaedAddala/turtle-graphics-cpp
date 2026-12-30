#include "Fractal.hpp"
#include "Player.hpp"

int main()
{
	Turtle turtle{.position = {-250, 145}, .width = 2};
	for (int side = 0; side < 3; ++side)
	{
		fractal(turtle, 500, {0, 60, -120, 60}, 4);
		turtle.right(120);
	}
	return play(turtle, "Koch snowflake", 5);
}
