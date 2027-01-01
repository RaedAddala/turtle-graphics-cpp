#include "Painter.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <numbers>

namespace turtle
{
View fit(const Turtle& turtle)
{
	if (turtle.lines.empty()) return {};
	Point low = turtle.lines.front().from, high = low;
	for (const Line& line : turtle.lines)
	{
		const double edge = line.width / 2;
		for (Point end : {line.from, line.to})
		{
			low = {std::min(low.real(), end.real() - edge), std::min(low.imag(), end.imag() - edge)};
			high = {std::max(high.real(), end.real() + edge), std::max(high.imag(), end.imag() + edge)};
		}
	}
	const bool fits =
		std::max(-low.real(), high.real()) <= viewWidth / 2.0 && std::max(-low.imag(), high.imag()) <= viewHeight / 2.0;
	if (fits) return {};

	const Point size = 1.05 * (high - low); // with a small margin
	return {(low + high) / 2.0, {std::max<double>(viewWidth, size.real()), std::max<double>(viewHeight, size.imag())}};
}

bool Painter::prepare(const View& newView, Color background)
{
	const int oldWidth = width, oldHeight = height;
	SDL_GetRenderOutputSize(renderer, &width, &height);
	if (width == oldWidth && height == oldHeight && view == newView) return false;

	view = newView;
	scale = std::min(width / view.size.real(), height / view.size.imag());
	SDL_DestroyTexture(canvas);
	canvas = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_TARGET, width, height);
	SDL_SetRenderTarget(renderer, canvas);
	SDL_SetRenderDrawColor(renderer, background.r, background.g, background.b, 255);
	SDL_RenderClear(renderer);
	return true;
}

void Painter::add(std::span<const Line> lines)
{
	SDL_SetRenderTarget(renderer, canvas);
	constexpr std::size_t group = 4096; // so that SDL does not keep the triangles of all the lines in memory
	for (std::size_t i = 0; i < lines.size(); i += group)
	{
		draw(lines.subspan(i, std::min(group, lines.size() - i)));
		SDL_FlushRenderer(renderer);
	}
	SDL_SetRenderTarget(renderer, nullptr);
	SDL_RenderTexture(renderer, canvas, nullptr, nullptr);
}

bool Painter::stretch(const View& newView) const
{
	const double zoom = view.size.real() / newView.size.real();
	if (zoom < 0.5 || zoom > 2) return false;

	const Point moved = (view.center - newView.center) * scale * zoom;
	const SDL_FRect place{float((1 - zoom) * width / 2 + moved.real()), float((1 - zoom) * height / 2 - moved.imag()),
	                      float(zoom * width), float(zoom * height)};
	SDL_RenderClear(renderer);
	return SDL_RenderTexture(renderer, canvas, nullptr, &place);
}

void Painter::drawTurtle(Point position, double heading, Color color) const
{
	const double size = std::min(width, height) / 480.0 / scale;
	const auto corner = [&](Point point)
	{ return position + size * point * std::exp(Point(0, heading / 180 * std::numbers::pi)); };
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
		const Point center = ((line.from + line.to) / 2.0 - view.center) * scale;
		const double reach = std::abs(line.to - line.from) / 2 * scale + radius + 1;
		// Also false if a number is infinite or NaN.
		const bool visible = reach < 1e9 && std::abs(center.real()) - reach <= width / 2.0 &&
		                     std::abs(center.imag()) - reach <= height / 2.0;
		if (!visible) continue;
		const double strength = std::min(1.0, 2 * radius / (radius + 0.5)); // lines under a pixel only get paler
		const int sides = 2 + int(2 * std::sqrt(radius));
		const int count = 2 * (sides + 1), first = int(corners.size());
		const Point ahead = line.to == line.from ? 1 : (line.to - line.from) / std::abs(line.to - line.from);
		for (int i = 0; i < count; ++i)
		{
			const bool atEnd = i <= sides;
			const double halfTurns = double(atEnd ? i : i - 1) / sides - 0.5;
			const Point outwards = ahead * std::polar(1.0, halfTurns * std::numbers::pi);
			const Point middle = ((atEnd ? line.to : line.from) - view.center) * scale;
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
