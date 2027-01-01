#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem tree{.axiom = "X",
	                   .rules = {{'X', "F[+@!'X][-@!'X]"}},
	                   .angle = 28,
	                   .shorter = 0.76,
	                   .thinner = 0.68,
	                   .colors = {{140, 95, 55}, {150, 130, 65}, {130, 175, 75}, {155, 225, 110}}};
	Turtle turtle{
		.position = {0, -330}, .heading = 90, .width = 26, .color = {125, 80, 50}, .background = {12, 18, 38}};
	draw(turtle, tree, 165, 12);
	return play(turtle, "Tree", 8);
}
