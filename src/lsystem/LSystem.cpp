#include <turtle/LSystem.hpp>
#include <stack>

namespace turtle
{
struct Pose
{
	Point position;
	double heading;
};

static void follow(Turtle& turtle, const LSystem& system, const std::string& text, double length, int level,
                   std::stack<Pose>& saved)
{
	for (char symbol : text)
	{
		const auto rule = system.rules.find(symbol);
		if (level > 0 && rule != system.rules.end())
		{
			follow(turtle, system, rule->second, length, level - 1, saved);
			continue;
		}
		switch (symbol)
		{
		case 'F':
			turtle.forward(length);
			break;
		case 'G':
		{
			const bool penDown = turtle.penDown;
			turtle.penDown = false;
			turtle.forward(length);
			turtle.penDown = penDown;
			break;
		}
		case '+':
			turtle.left(system.angle);
			break;
		case '-':
			turtle.right(system.angle);
			break;
		case '[':
			saved.push({turtle.position, turtle.heading});
			break;
		case ']':
			if (saved.empty()) break;
			turtle.position = saved.top().position;
			turtle.heading = saved.top().heading;
			saved.pop();
			break;
		default:
			break;
		}
	}
}

void draw(Turtle& turtle, const LSystem& system, double length, int level)
{
	std::stack<Pose> saved;
	follow(turtle, system, system.axiom, length, level, saved);
}
}
