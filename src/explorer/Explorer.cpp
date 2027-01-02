#include "Explorer.hpp"
#include "../lsystem/Pen.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <turtle/Explorer.hpp>

namespace turtle
{
/// What a symbol grows into: where it leaves the pen, and a circle around its lines.
struct Part
{
	Pen end;
	Point middle{};
	double radius = -std::numeric_limits<double>::infinity();
};

struct Explorer
{
	Turtle turtle;
	LSystem system;
	std::vector<std::map<char, Part>> levels{{{'F', {{1}, 0.5, 0.5}}}};

	Pen walk(const std::string& text, std::size_t level, Pen pen, const auto& visit) const
	{
		std::stack<Pen> saved;
		for (char symbol : text)
		{
			const auto found = levels[level].find(symbol);
			if (found == levels[level].end())
			{
				pen.apply(symbol, system, saved);
				continue;
			}
			const auto& [end, middle, radius] = found->second;
			const Pen next{pen.place(end.position), std::remainder(pen.heading + end.heading, 360),
			               pen.length * end.length, pen.width * end.width, pen.colorChanges + end.colorChanges};
			if (radius > 0) visit(symbol, pen, next, pen.place(middle), radius * std::abs(pen.length));
			pen = next;
		}
		return pen;
	}

	Part measure(const std::string& text, std::size_t level) const
	{
		Part whole;
		const auto add = [&](char, const Pen&, const Pen&, Point middle, double radius)
		{
			const double apart = std::abs(middle - whole.middle);
			const double both = std::max({whole.radius, radius, (apart + radius + whole.radius) / 2});
			if (apart > 0) whole.middle += std::min((both - whole.radius) / apart, 1.0) * (middle - whole.middle);
			whole.radius = both;
		};
		whole.end = walk(text, level, {}, add);
		return whole;
	}

	void grow()
	{
		for (double largest = 0; levels.size() < 100 && largest < 1e13;)
		{
			auto next = levels.front();
			for (const auto& [symbol, text] : system.rules)
			{
				next[symbol] = measure(text, levels.size() - 1);
				largest = std::max(largest, next[symbol].radius);
			}
			levels.push_back(next);
		}
	}

	std::vector<Line> visible(const Pen& start, const View& view, double detail) const
	{
		std::vector<Line> lines;
		int work = 50000; // without the axiom, because a long one would never finish
		const auto follow = [&](const auto& self, const std::string& text, std::size_t level, const Pen& first) -> void
		{
			const auto visit = [&](char symbol, const Pen& pen, const Pen& next, Point middle, double radius)
			{
				const Point away = middle - view.center;
				const double outside = std::max(std::abs(away.real()) - view.size.real() / 2,
				                                std::abs(away.imag()) - view.size.imag() / 2);
				if (level < levels.size() - 1 && --work < 0) return;
				if (outside > radius || radius < detail / 50) return;

				const bool grows = level > 0 && system.rules.contains(symbol);
				if (grows && 2 * radius > detail)
					self(self, system.rules.at(symbol), level - 1, pen);
				else
					lines.push_back(
						{pen.position, next.position, grows ? 0 : pen.width, pen.pick(turtle.color, system.colors)});
			};
			walk(text, level, first, visit);
		};
		follow(follow, system.axiom, levels.size() - 1, start);
		return work < 0 ? visible(start, view, 1.5 * detail) : lines;
	}
};

Scene explorerScene(Turtle& turtle, const LSystem& system)
{
	turtle.lines.clear();
	Explorer explorer{turtle, system};
	explorer.grow();
	Pen start{.heading = turtle.heading};
	start.length = 1e4 / explorer.measure(system.axiom, explorer.levels.size() - 1).radius;
	const Turtle whole{.lines = explorer.visible(start, {0, {1e5, 1e5}}, 50)};
	const View home = fit(whole);

	// Lines with a width never get finer, so the zoom ends when the longest is 1000 windows long.
	double mostZoom = 1e9;
	for (const Line& line : whole.lines)
		if (line.width > 0) mostZoom = std::min(mostZoom, 1000 * home.size.real() / std::abs(line.to - line.from));
	const double thinnest = mostZoom < 1e9 ? 1 : turtle.width;
	start.width = turtle.width * home.size.real() / viewWidth;

	const auto detailed = [=](const View& view, Point size, double pixel)
	{
		Turtle drawing{.lines = explorer.visible(start, {view.center, size}, 6 * pixel)};
		for (Line& line : drawing.lines)
			line.width = std::max(line.width, thinnest * view.size.real() / viewWidth);
		const auto colored = [](const auto& rule) { return rule.second.find('\'') != std::string::npos; };
		if (std::ranges::none_of(explorer.system.rules, colored)) fade(drawing, explorer.system.colors);
		return drawing.lines;
	};
	const auto frame = [detailed, background = turtle.background](Painter& painter, const View& view, double, bool)
	{
		const bool empty = painter.prepare(view, background);
		const double pixel = 1 / painter.scale;
		const Point size = pixel * Point(painter.width, painter.height);
		painter.add(empty ? detailed(view, size, pixel) : std::vector<Line>{});
		return false;
	};

	const double zoom = std::max(home.size.real() / viewWidth, home.size.imag() / viewHeight);
	turtle.lines = detailed(home, zoom * Point(viewWidth, viewHeight), zoom);
	for (Line& line : turtle.lines)
	{
		line.from = (line.from - home.center) / zoom;
		line.to = (line.to - home.center) / zoom;
		line.width /= zoom;
	}
	return {home, mostZoom, frame};
}

int explore(Turtle turtle, const LSystem& system, const std::string& title)
{
	return run(title, explorerScene(turtle, system));
}

int fly(Turtle turtle, const LSystem& system, const std::string& file, double seconds, double zoom, int width)
{
	const Scene scene = explorerScene(turtle, system);
	return saveGif(scene, file, seconds, std::max(1.0, std::min(zoom, scene.mostZoom)), width);
}
}
