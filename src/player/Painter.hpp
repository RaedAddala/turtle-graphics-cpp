#pragma once
#include <span>
#include <turtle/Turtle.hpp>

struct SDL_Renderer;
struct SDL_Texture;

namespace turtle
{
/// The size of the window in turtle steps.
constexpr int viewWidth = 1280, viewHeight = 720;

struct View
{
	Point center{}, size{viewWidth, viewHeight};
	bool operator==(const View&) const = default;
};

/// Larger drawings are centered and zoomed out.
View fit(const Turtle& turtle);

/// Finished lines stay on a canvas, so each frame only adds the new ones.
struct Painter
{
	SDL_Renderer* renderer;
	SDL_Texture* canvas = nullptr;
	View view{};
	int width = 0, height = 0;
	double scale = 1;

	/// Returns true if the canvas is new and needs all the lines again.
	bool prepare(const View& newView, Color background);
	void clear() { width = 0; }
	void add(std::span<const Line> lines);
	void showCanvas() const;

	/// Draws lines with round ends and a soft edge, one pixel wide. A line without length is a dot.
	void draw(std::span<const Line> lines) const;
	void drawTurtle(Point position, double heading, Color color) const;
};
}
