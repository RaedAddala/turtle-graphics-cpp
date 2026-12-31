#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem dragon{"FX", {{'X', "X+YF+"}, {'Y', "-FX-Y"}}, 90};
	Turtle turtle{.width = 3, .background = {12, 18, 38}};
	draw(turtle, dragon, 10, 12);

	for (std::size_t i = 0; i < turtle.lines.size(); ++i)
		turtle.lines[i].color = mix({255, 210, 90}, {230, 60, 110}, double(i) / double(turtle.lines.size()));
	return play(turtle, "Dragon curve", 8);
}
