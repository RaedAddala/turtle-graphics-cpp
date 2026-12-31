#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
#include <algorithm>
#include <cmath>
using namespace turtle;

int main()
{
	const LSystem cantor{"F", {{'F', "FGF"}, {'G', "GGG"}}};
	Turtle turtle{.color = {240, 200, 120}, .background = {12, 18, 38}};

	// One row for each level.
	for (int level = 0; level < 6; ++level)
	{
		const double length = 1200 / std::pow(3, level);
		turtle.position = {-600, 250.0 - 100 * level};
		turtle.width = std::min(24.0, length / 2);
		draw(turtle, cantor, length, level);
	}
	return play(turtle, "Cantor set", 5);
}
