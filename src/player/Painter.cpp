#include "Painter.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <numbers>

namespace turtle
{
Painter::Painter(SDL_Renderer* renderer, const Turtle& turtle) : renderer(renderer), turtle(turtle)
{
	if (turtle.lines.empty()) return;
	Point low = turtle.lines.front().from, high = low;
	for (const Line& line : turtle.lines)
	{
		length += std::abs(line.to - line.from);
		const double edge = line.width / 2;
		for (Point end : {line.from, line.to})
		{
			low = {std::min(low.real(), end.real() - edge), std::min(low.imag(), end.imag() - edge)};
			high = {std::max(high.real(), end.real() + edge), std::max(high.imag(), end.imag() + edge)};
		}
	}
	const bool fits =
		std::max(-low.real(), high.real()) <= viewWidth / 2.0 && std::max(-low.imag(), high.imag()) <= viewHeight / 2.0;
	if (fits) return;

	const Point size = 1.05 * (high - low); // with a small margin
	center = (low + high) / 2.0;
	view = {std::max(view.real(), size.real()), std::max(view.imag(), size.imag())};
}

void Painter::clear()
{
	SDL_DestroyTexture(canvas);
	canvas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, width, height);
	SDL_SetRenderTarget(renderer, canvas);
	SDL_SetRenderDrawColor(renderer, turtle.background.r, turtle.background.g, turtle.background.b, 255);
	SDL_RenderClear(renderer);
	finished = 0;
	walked = 0;
}

void Painter::paint(double progress, bool withTurtle)
{
	const std::span<const Line> lines = turtle.lines;
	const int oldWidth = width, oldHeight = height;
	SDL_GetRenderOutputSize(renderer, &width, &height);
	scale = std::min(width / view.real(), height / view.imag());
	const double steps = progress * length;
	if (width != oldWidth || height != oldHeight || steps < walked) clear();

	const std::size_t first = finished;
	for (; finished < lines.size(); ++finished)
	{
		const double next = walked + std::abs(lines[finished].to - lines[finished].from);
		if (next > steps) break;
		walked = next;
	}
	SDL_SetRenderTarget(renderer, canvas);
	constexpr std::size_t group = 4096; // so that SDL does not keep the triangles of all the lines in memory
	for (std::size_t i = first; i < finished; i += group)
	{
		draw(lines.subspan(i, std::min(group, finished - i)));
		SDL_FlushRenderer(renderer);
	}
	SDL_SetRenderTarget(renderer, nullptr);
	SDL_RenderTexture(renderer, canvas, nullptr, nullptr);

	if (finished == lines.size())
	{
		if (withTurtle) drawTurtle(turtle.position, turtle.heading, turtle.color);
		return;
	}
	Line line = lines[finished];
	line.to = line.from + (steps - walked) * (line.to - line.from) / std::abs(line.to - line.from);
	draw({&line, 1});
	if (withTurtle) drawTurtle(line.to, line.heading, line.color);
}

void Painter::drawTurtle(Point position, double heading, Color color) const
{
	const double size = std::min(width, height) / 480.0 / scale;
	const auto corner = [&](Point point)
	{ return position + size * point * std::polar(1.0, heading / 180 * std::numbers::pi); };
	const Point leftWing = corner({-9, 5}), notch = corner({-7, 0}), rightWing = corner({-9, -5});
	const double thick = 3.2 * size;
	const Line arrow[] = {{position, leftWing, thick, color},
	                      {leftWing, notch, thick, color},
	                      {notch, rightWing, thick, color},
	                      {rightWing, position, thick, color},
	                      {position, notch, thick, color}};
	draw(arrow);
}

void Painter::draw(std::span<const Line> lines) const
{
	std::vector<SDL_Vertex> corners;
	std::vector<int> triangles;
	for (const Line& line : lines)
	{
		if (!line.penDown || line.width <= 0) continue;
		const double radius = line.width / 2 * scale;
		const double strength = std::min(1.0, 2 * radius / (radius + 0.5)); // lines under a pixel only get paler
		const int sides = 2 + int(2 * std::sqrt(radius));
		const int count = 2 * (sides + 1), first = int(corners.size());
		const Point ahead = line.to == line.from ? 1 : (line.to - line.from) / std::abs(line.to - line.from);
		for (int i = 0; i < count; ++i)
		{
			const bool atEnd = i <= sides;
			const double halfTurns = double(atEnd ? i : i - 1) / sides - 0.5;
			const Point outwards = ahead * std::polar(1.0, halfTurns * std::numbers::pi);
			const Point middle = ((atEnd ? line.to : line.from) - center) * scale;
			for (float alpha : {1.0f, 0.0f})
			{
				const Point corner = middle + std::max(radius + 0.5 - alpha, 0.0) * outwards;
				corners.push_back(
					{{float(width / 2.0 + corner.real()), float(height / 2.0 - corner.imag())},
				     {line.color.r / 255.0f, line.color.g / 255.0f, line.color.b / 255.0f, float(alpha * strength)},
				     {}});
			}
			const int inner = first + 2 * i, next = first + 2 * ((i + 1) % count);
			if (i > 1) triangles.insert(triangles.end(), {first, inner - 2, inner});
			triangles.insert(triangles.end(), {inner, inner + 1, next, inner + 1, next, next + 1});
		}
	}
	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_RenderGeometry(renderer, nullptr, corners.data(), int(corners.size()), triangles.data(), int(triangles.size()));
}
}
