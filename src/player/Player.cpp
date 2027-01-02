#include "Scene.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <turtle/Player.hpp>

namespace turtle
{
Scene animate(const Turtle& turtle, double seconds, std::size_t first)
{
	std::vector<double> walked(turtle.lines.size());
	std::transform_inclusive_scan(
		turtle.lines.begin(), turtle.lines.end(), walked.begin(), std::plus{},
		[](const Line& line) { return std::abs(line.to - line.from); }, 0.0);
	const double length = walked.empty() ? 0 : walked.back();
	const double before = first == 0 ? 0 : walked[first - 1];
	std::size_t painted = walked.size() + 1; // so that the first frame clears the canvas

	const auto frame = [=, &turtle](Painter& painter, const View& view, double now, bool withTurtle) mutable
	{
		const double steps = now < seconds ? std::lerp(before, length, now / seconds) : length;
		const auto finished = std::size_t(std::ranges::upper_bound(walked, steps) - walked.begin());
		if (finished < painted) painter.clear();
		if (painter.prepare(view, turtle.background)) painted = 0;
		painter.add(std::span(turtle.lines).subspan(painted, finished - painted));
		painted = finished;

		Line last{turtle.position, turtle.position, 0, turtle.color, false, turtle.heading};
		if (finished < walked.size())
		{
			last = turtle.lines[finished];
			last.to -= (walked[finished] - steps) * (last.to - last.from) / std::abs(last.to - last.from);
		}
		painter.draw({&last, 1});
		if (withTurtle && turtle.visible) painter.drawTurtle(last.to, last.heading, last.color);
		return now < seconds;
	};
	return {fit(turtle), 1000, frame};
}

void change(Scene& scene, Turtle& shown, const Turtle& turtle, const Scene& explored)
{
	const auto added = std::ranges::mismatch(shown.lines, turtle.lines, {}, &Line::to, &Line::to).in2;
	const auto first = std::size_t(added - turtle.lines.begin());
	double length = 0;
	for (const Line& line : std::span(added, turtle.lines.end()))
		length += std::abs(line.to - line.from);
	shown = turtle;
	scene = explored.frame ? explored : animate(shown, std::clamp(length / 2000, 0.2, 8.0), first);
	SDL_Event changed{.type = SDL_EVENT_USER};
	SDL_PushEvent(&changed);
}

int show(const Turtle& turtle, const std::string& title)
{
	return play(turtle, title, 0);
}

int play(const Turtle& turtle, const std::string& title, double seconds)
{
	return run(title, animate(turtle, seconds));
}
}
