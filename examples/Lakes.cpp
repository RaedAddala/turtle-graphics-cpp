#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
	const LSystem lakes{"F+F+F+F", {{'F', "F+G-FF+F+FF+FG+FF-G+FF-F-FF-FG-FFF"}, {'G', "GGGGGG"}}, 90};
	Turtle turtle{.position = {-189, -189}, .width = 3.5, .background = {12, 18, 38}};
	draw(turtle, lakes, 10.5, 2);
	fade(turtle, {{100, 240, 190}, {80, 150, 255}, {210, 100, 250}});
	return play(turtle, "Islands and lakes", 8);
}
