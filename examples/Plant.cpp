#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
#include <cmath>
using namespace turtle;

int main()
{
	const LSystem plant{"X", {{'X', "F+[[X]-X]-F[-FX]+X"}, {'F', "FF"}}, 25};
	const Point root{-290, -330};
	Turtle turtle{.position = root, .heading = 65, .background = {12, 18, 38}};
	draw(turtle, plant, 2.4, 7);

	for (Line& line : turtle.lines)
	{
		const double height = std::abs(line.to - root) / 820;
		line.color = mix({130, 85, 50}, {150, 235, 110}, std::sqrt(height));
		line.width = 1 + 6 * std::pow(1 - height, 3);
	}
	return play(turtle, "Plant", 8);
}
