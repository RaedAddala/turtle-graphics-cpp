#include "Window.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <locale>
#include <memory>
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

int show(const Turtle& turtle, const std::string& title)
{
	return play(turtle, title, 0);
}

int play(const Turtle& turtle, const std::string& title, double seconds)
{
	return run(title, animate(turtle, seconds));
}

Camera camera(const Scene& scene, int width)
{
	// Painted at twice the size and then scaled down, because SDL draws thin lines unevenly without a graphics card.
	const int height = width * viewHeight / viewWidth;
	SDL_Surface* large = SDL_CreateSurface(2 * width, 2 * height, SDL_PIXELFORMAT_XRGB8888);
	const auto destroy = [large](SDL_Renderer* renderer)
	{
		SDL_DestroyRenderer(renderer);
		SDL_DestroySurface(large);
	};
	const std::shared_ptr<SDL_Renderer> renderer(SDL_CreateSoftwareRenderer(large), destroy);

	return [=, painter = Painter{renderer.get()}](const View& view, double seconds, bool withTurtle) mutable
	{
		if (renderer) scene.frame(painter, view, seconds, withTurtle);
		SDL_RenderPresent(renderer.get());
		return SDL_ScaleSurface(large, width, height, SDL_SCALEMODE_LINEAR);
	};
}

static std::ostream& operator<<(std::ostream& out, Color color)
{
	return out << "rgb(" << int(color.r) << ',' << int(color.g) << ',' << int(color.b) << ')';
}

static bool saveSvg(const Turtle& turtle, const std::string& file, int width)
{
	const View view = fit(turtle);
	const double zoom = std::max(view.size.real() / viewWidth, view.size.imag() / viewHeight);
	const Point size = zoom * Point(viewWidth, viewHeight), corner = view.center - std::conj(size) / 2.0;

	std::ofstream svg(file);
	svg.imbue(std::locale::classic());
	svg << "<svg xmlns='http://www.w3.org/2000/svg' width='" << width << "' viewBox='0 0 " << size.real() << ' '
		<< size.imag() << "' fill='none' stroke-linecap='round' stroke-linejoin='round'>\n<path fill='"
		<< turtle.background << "' d='M0 0H" << size.real() << 'V' << size.imag() << "H0";

	const auto write = [&](char command, Point point)
	{ svg << command << point.real() - corner.real() << ' ' << corner.imag() - point.imag(); };
	Line last{};
	for (const Line& line : turtle.lines)
	{
		if (!line.penDown || !(line.width > 0) || !std::isfinite(std::abs(line.from) + std::abs(line.to))) continue;
		const bool same = line.color == last.color && line.width == last.width;
		if (!same) svg << "'/>\n<path stroke='" << line.color << "' stroke-width='" << line.width << "' d='";
		if (!same || line.from != last.to) write('M', line.from);
		write('L', line.to);
		last = line;
	}
	svg << "'/>\n</svg>\n";
	return bool(svg.flush());
}

int save(const Turtle& turtle, const std::string& file, int width)
{
	if (!validWidth(file, width)) return 1;
	if (file.ends_with(".svg"))
	{
		const bool saved = saveSvg(turtle, file, width);
		SDL_Log("%s: %s", file.c_str(), saved ? "saved" : "could not be written");
		return !saved;
	}
	const Scene scene = animate(turtle, 0);
	return !savePicture(camera(scene, width)(scene.home, 0, false), file);
}
}
