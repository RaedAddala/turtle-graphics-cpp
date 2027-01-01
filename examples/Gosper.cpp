#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem gosper{"FX", {{'X', "X+YF++YF-FX--FXFX-YF+"}, {'Y', "-FX+YFYF++YF+FX--FX-Y"}}, 60};
	Turtle turtle{.position = {98, -326}, .width = 5.5, .background = {12, 18, 38}};
	draw(turtle, gosper, 12.15, 4);
	fade(turtle, {{255, 225, 120}, {250, 110, 80}, {190, 50, 140}, {90, 60, 200}});
	return play(turtle, "Gosper curve", 8);
}
