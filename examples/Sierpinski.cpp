#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem sierpinski{"YF", {{'X', "YF+XF+Y"}, {'Y', "XF-YF-X"}}, 60};
	Turtle turtle{.position = {-320, -275}, .width = 3, .background = {12, 18, 38}};
	draw(turtle, sierpinski, 10, 6);

	for (std::size_t i = 0; i < turtle.lines.size(); ++i)
		turtle.lines[i].color = mix({90, 220, 200}, {80, 120, 240}, double(i) / double(turtle.lines.size()));
	return play(turtle, "Sierpinski triangle", 8);
}
