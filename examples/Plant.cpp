#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem plant{"X", {{'X', "F+[[X]-X]-F[-FX]+X"}, {'F', "FF"}}, 25};
	Turtle turtle{
		.position = {-290, -330}, .heading = 65, .width = 2, .color = {120, 210, 110}, .background = {12, 18, 38}};
	draw(turtle, plant, 4.8, 6);
	return play(turtle, "Plant", 8);
}
