#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem dragon{"FX", {{'X', "X+YF+"}, {'Y', "-FX-Y"}}, 90};
	Turtle turtle{.heading = 90, .width = 7, .background = {12, 18, 38}};
	draw(turtle, dragon, 7, 14);
	fade(turtle, {{255, 225, 120}, {250, 110, 80}, {190, 50, 140}, {90, 60, 200}});
	return play(turtle, "Dragon curve", 8);
}
