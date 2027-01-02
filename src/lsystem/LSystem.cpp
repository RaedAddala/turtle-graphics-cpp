#include "Pen.hpp"
#include <algorithm>
#include <numbers>

namespace turtle
{
Point Pen::place(Point point) const
{
	return position + length * point * std::exp(Point(0, heading * (std::numbers::pi / 180)));
}

void Pen::apply(char symbol, const LSystem& system, std::stack<Pen>& saved)
{
	if (symbol == 'F' || symbol == 'G') position = place(1);
	if (symbol == '+') heading += system.angle;
	if (symbol == '-') heading -= system.angle;
	if (symbol == '|') heading += 180;
	if (symbol == '@') length *= system.shorter;
	if (symbol == '!') width *= system.thinner;
	if (symbol == '\'') ++colorChanges;
	if (symbol == '[') saved.push(*this);
	if (symbol == ']' && !saved.empty())
	{
		*this = saved.top();
		saved.pop();
	}
}

Color Pen::pick(Color first, const std::vector<Color>& others) const
{
	return colorChanges == 0 || others.empty() ? first : others[std::min(colorChanges, others.size()) - 1];
}

bool draw(Turtle& turtle, const LSystem& system, double length, int level, std::size_t most)
{
	std::string text = system.axiom;
	for (; level > 0; --level)
	{
		std::string next;
		for (char symbol : text)
		{
			next += system.rules.contains(symbol) ? system.rules.at(symbol) : std::string(1, symbol);
			if (next.size() > most) return false;
		}
		text.swap(next);
	}

	Pen pen{turtle.position, turtle.heading, length, turtle.width};
	std::stack<Pen> saved;
	for (char symbol : text)
	{
		const Point from = pen.position;
		pen.apply(symbol, system, saved);
		if (symbol == 'F' || symbol == 'G')
			turtle.lines.push_back({from, pen.position, pen.width, pen.pick(turtle.color, system.colors),
			                        turtle.penDown && symbol == 'F', pen.heading});
	}
	turtle.position = pen.position;
	turtle.heading = pen.heading;
	turtle.width = pen.width;
	turtle.color = pen.pick(turtle.color, system.colors);
	return true;
}
}
