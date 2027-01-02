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
/// - |: turns around
/// - @ and !: make the next lines shorter and thinner
/// - ': takes the next of the colors
/// - [ and ]: save all of this with the position, and return to it
/// - other letters: do nothing, they only help the rules
struct LSystem
{
	std::string axiom;
	std::map<char, std::string> rules;
	double angle = 0;
	double shorter = 0.7, thinner = 0.7;
	std::vector<Color> colors{};
};

/// Draws an L-system with lines of this length.
/// Every level multiplies the number of lines, so a high level can fill the memory.
/// Draws nothing and returns false if it needs more symbols than `most`.
bool draw(Turtle& turtle, const LSystem& system, double length, int level, std::size_t most = std::string::npos);
}
