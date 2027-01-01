#pragma once
#include <stack>
#include <turtle/LSystem.hpp>

namespace turtle
{
struct Pen
{
	Point position{};
	double heading = 0, length = 1, width = 1;
	std::size_t colorChanges = 0;

	/// Where a point of a drawing is if the drawing starts here instead of at (0, 0).
	Point place(Point point) const;
	void apply(char symbol, const LSystem& system, std::stack<Pen>& saved);
	Color pick(Color first, const std::vector<Color>& others) const;
};
}
