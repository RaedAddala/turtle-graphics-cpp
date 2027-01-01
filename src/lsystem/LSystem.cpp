#include <turtle/LSystem.hpp>
#include <stack>
#include <tuple>

namespace turtle
{
void draw(Turtle& turtle, const LSystem& system, double length, int level)
{
	std::string text = system.axiom;
	for (; level > 0; --level)
	{
		std::string next;
		for (char symbol : text)
			next += system.rules.contains(symbol) ? system.rules.at(symbol) : std::string(1, symbol);
		text.swap(next);
	}

	const bool penDown = turtle.penDown;
	std::size_t nextColor = 0;
	auto state = std::tie(turtle.position, turtle.heading, turtle.width, turtle.color, length, nextColor);
	std::stack<std::tuple<Point, double, double, Color, double, std::size_t>> saved;
	for (char symbol : text)
	{
		turtle.penDown = penDown && symbol != 'G';
		if (symbol == 'F' || symbol == 'G') turtle.forward(length);
		if (symbol == '+') turtle.left(system.angle);
		if (symbol == '-') turtle.right(system.angle);
		if (symbol == '|') turtle.left(180);
		if (symbol == '@') length *= system.shorter;
		if (symbol == '!') turtle.width *= system.thinner;
		if (symbol == '\'' && nextColor < system.colors.size()) turtle.color = system.colors[nextColor++];
		if (symbol == '[') saved.push(state);
		if (symbol == ']' && !saved.empty())
		{
			state = saved.top();
			saved.pop();
		}
	}
	turtle.penDown = penDown;
}
}
