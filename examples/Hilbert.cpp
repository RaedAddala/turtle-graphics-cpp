#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem hilbert{"X", {{'X', "+YF-XFX-FY+"}, {'Y', "-XF+YFY+FX-"}}, 90};
	Turtle turtle{.position = {-330.75, -330.75}, .width = 4.5, .background = {12, 18, 38}};
	draw(turtle, hilbert, 10.5, 6);
	fade(turtle, {{255, 200, 90}, {245, 90, 110}, {130, 80, 230}, {60, 190, 240}});
	return play(turtle, "Hilbert curve", 8);
}
