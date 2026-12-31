#pragma once
#include <map>
#include <string>
#include <turtle/Turtle.hpp>

namespace turtle
{
/// Describes a fractal as text. At every level, each symbol that has a rule is replaced by it.
/// - F: moves forward and draws a line
/// - G: moves forward without drawing
/// - + and -: turn left and right by the angle, in degrees
/// - [ and ]: save the position and heading, and return to them
/// - other letters: do nothing, they only help the rules
struct LSystem
{
	std::string axiom;
	std::map<char, std::string> rules;
	double angle = 0;
};

/// Draws an L-system with lines of the same length.
/// Every level multiplies the number of lines, so a high level can fill the memory.
void draw(Turtle& turtle, const LSystem& system, double length, int level);
}
