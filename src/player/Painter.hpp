#pragma once
#include <span>
#include <turtle/Turtle.hpp>

struct SDL_Renderer;
struct SDL_Texture;

namespace turtle
{
/// The view in turtle steps. Larger drawings are centered and zoomed out to fit.
constexpr int viewWidth = 1280, viewHeight = 720;

struct View
{
	Point center{}, size{viewWidth, viewHeight};
	bool operator==(const View&) const = default;
};

View fit(const Turtle& turtle);

/// Finished lines stay on a canvas, so each frame only adds the new ones and shows it.
/// - scale: pixels per step
struct Painter
{
	SDL_Renderer* renderer;
	SDL_Texture* canvas = nullptr;
	View view{};
	int width = 0, height = 0;
	double scale = 1;

	/// Returns true if the canvas is new and needs all the lines again.
	bool prepare(const View& newView, Color background);
	void clear() { view.size = 0; }
	void add(std::span<const Line> lines);

	/// Shows the canvas as it looks in another view. Quick, but not sharp: returns false if it is not good enough.
	bool stretch(const View& newView) const;

	/// Draws lines with round ends and a soft edge, one pixel wide. A line without length is a dot.
	void draw(std::span<const Line> lines) const;
	void drawTurtle(Point position, double heading, Color color) const;
};
}
