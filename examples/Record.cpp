#include <turtle/Explorer.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem dragon{"FX", {{'X', "X+YF+"}, {'Y', "-FX-Y"}}, 90};
	Turtle turtle{.heading = 90, .width = 7, .background = {12, 18, 38}};
	draw(turtle, dragon, 7, 14);
	fade(turtle, {{255, 225, 120}, {250, 110, 80}, {190, 50, 140}, {90, 60, 200}});
	record(turtle, "drawing.gif", 6);

	const LSystem koch{.axiom = "F--F--F",
	                   .rules = {{'F', "F+F--F+F"}},
	                   .angle = 60,
	                   .colors = {{255, 255, 255}, {90, 150, 250}, {255, 255, 255}}};
	return fly({.width = 3, .background = {12, 18, 38}}, koch, "flight.gif", 8, 1e6, 480);
}
