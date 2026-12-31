#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem sierpinski{"YF", {{'X', "YF+XF+Y"}, {'Y', "XF-YF-X"}}, 60};
	Turtle turtle{.position = {-384, -330}, .width = 1.6, .background = {12, 18, 38}};
	draw(turtle, sierpinski, 3, 8);
	fade(turtle, {{100, 240, 190}, {80, 150, 255}, {210, 100, 250}});
	return play(turtle, "Sierpinski triangle", 8);
}
