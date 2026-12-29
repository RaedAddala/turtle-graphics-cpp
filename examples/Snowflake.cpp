#include "Fractal.hpp"
#include "Window.hpp"

void TurtleDoMagic(Turtle &turtle)
{
	turtle.position = {-250, 145};
	turtle.width = 2;
	for (int side = 0; side < 3; ++side)
	{
		fractal(turtle, 500, {0, 60, -120, 60}, 4);
		turtle.right(120);
	}
}
