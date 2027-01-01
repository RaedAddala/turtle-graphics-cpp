#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem plant{.axiom = "X",
	                    .rules = {{'X', "F+[['!X]-'!X]-F[-F'!X]+'!X"}, {'F', "FF"}},
	                    .angle = 25,
	                    .thinner = 0.72,
	                    .colors = {{120, 110, 55}, {115, 145, 65}, {120, 185, 85}, {150, 235, 110}}};
	Turtle turtle{
		.position = {-290, -330}, .heading = 65, .width = 7, .color = {130, 85, 50}, .background = {12, 18, 38}};
	draw(turtle, plant, 2.4, 7);
	return play(turtle, "Plant", 8);
}
