#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem levy{"F", {{'F', "+F--F+"}}, 45};
	Turtle turtle{.position = {-256, -192}, .width = 2, .background = {12, 18, 38}};
	draw(turtle, levy, 4, 14);
	fade(turtle, {{100, 240, 190}, {80, 150, 255}, {210, 100, 250}});
	return play(turtle, "Levy curve", 8);
}
