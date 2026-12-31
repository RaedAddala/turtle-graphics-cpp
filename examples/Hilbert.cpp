#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem hilbert{"X", {{'X', "+YF-XFX-FY+"}, {'Y', "-XF+YFY+FX-"}}, 90};
	Turtle turtle{.position = {-325, -325}, .width = 7, .background = {12, 18, 38}};
	draw(turtle, hilbert, 21, 5);

	for (std::size_t i = 0; i < turtle.lines.size(); ++i)
		turtle.lines[i].color = mix({250, 120, 90}, {120, 90, 240}, double(i) / double(turtle.lines.size()));
	return play(turtle, "Hilbert curve", 8);
}
