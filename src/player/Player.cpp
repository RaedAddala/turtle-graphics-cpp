#include "Window.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <numeric>
#include <turtle/Player.hpp>

namespace turtle
{
static Frame animate(const Turtle& turtle, double seconds)
{
	std::vector<double> ends(turtle.lines.size()); // the distance walked at the end of each line
	std::transform_inclusive_scan(turtle.lines.begin(), turtle.lines.end(), ends.begin(), std::plus{},
	                              [](const Line& line) { return std::abs(line.to - line.from); });
	const double length = ends.empty() ? 0 : ends.back();

	return [=, &turtle, view = fit(turtle), painted = std::size_t(0)](Painter& painter, double now,
	                                                                  bool withTurtle) mutable
	{
		const double steps = now < seconds ? now / seconds * length : length;
		const auto finished = std::size_t(std::ranges::upper_bound(ends, steps) - ends.begin());
		if (finished < painted) painter.clear();
		if (painter.prepare(view, turtle.background)) painted = 0;
		painter.add(std::span(turtle.lines).subspan(painted, finished - painted));
		painter.showCanvas();
		painted = finished;

		Line last{turtle.position, turtle.position, 0, turtle.color, false, turtle.heading};
		if (finished < ends.size())
		{
			last = turtle.lines[finished];
			last.to -= (ends[finished] - steps) * (last.to - last.from) / std::abs(last.to - last.from);
		}
		painter.draw({&last, 1});
		if (withTurtle && turtle.visible) painter.drawTurtle(last.to, last.heading, last.color);
		return now < seconds;
	};
}

int show(const Turtle& turtle, const std::string& title)
{
	return play(turtle, title, 0);
}

int play(const Turtle& turtle, const std::string& title, double seconds)
{
	return run(title, animate(turtle, seconds));
}

int save(const Turtle& turtle, const std::string& file, int width)
{
	if (width < 16 || width > 16384)
	{
		SDL_Log("%s: the width must be from 16 to 16384 pixels", file.c_str());
		return 1;
	}
	// Painted at twice the size and then scaled down, because SDL draws thin lines unevenly without a graphics card.
	const int height = width * viewHeight / viewWidth;
	SDL_Surface* large = SDL_CreateSurface(2 * width, 2 * height, SDL_PIXELFORMAT_XRGB8888);
	SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(large);
	if (renderer)
	{
		Painter painter{renderer};
		animate(turtle, 0)(painter, 0, false);
	}
	SDL_RenderPresent(renderer);

	const bool saved = savePicture(SDL_ScaleSurface(large, width, height, SDL_SCALEMODE_LINEAR), file);
	SDL_DestroyRenderer(renderer);
	SDL_DestroySurface(large);
	return !saved;
}
}
