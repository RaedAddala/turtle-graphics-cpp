#include "Fractal.hpp"

void fractal(Turtle& turtle, double length, std::initializer_list<double> turns, int level)
{
	if (level <= 0) return turtle.forward(length);

	Turtle ruler; // walks the shape in steps of 1 to find where it ends
	for (double turn : turns)
	{
		ruler.left(turn);
		ruler.forward(1);
	}
	if (std::abs(ruler.position) < 1e-9) return; // it ends where it started, so no size gives the right length

	Turtle compass;
	compass.lookAt(ruler.position);

	const double heading = turtle.heading;
	turtle.right(compass.heading);
	for (double turn : turns)
	{
		turtle.left(turn);
		fractal(turtle, length / std::abs(ruler.position), turns, level - 1);
	}
	turtle.heading = heading;
}
