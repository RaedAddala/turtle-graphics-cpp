#pragma once
#include <span>
#include <turtle/Turtle.hpp>

struct SDL_Renderer;
struct SDL_Texture;

namespace turtle
{
/// The view in turtle steps. Larger drawings are centered and zoomed out to fit.
constexpr int viewWidth = 1280, viewHeight = 720;

/// Paints a drawing. One that does not fit in the view is centered and zoomed out.
/// Finished lines stay on a canvas, so each frame only adds the new ones.
/// - center, view: middle and size of what the window shows, in steps
/// - length: of all the lines together
/// - finished, walked: number and length of the lines on the canvas
/// - scale: pixels per step
class Painter
{
  public:
	Painter(SDL_Renderer* renderer, const Turtle& turtle);

	/// Paints the drawing up to a progress from 0 to 1.
	void paint(double progress, bool withTurtle);
	void clear();

  private:
	/// Draws lines with round ends and a soft edge, one pixel wide. A line without length is a dot.
	void draw(std::span<const Line> lines) const;

	/// Draws Python's arrow, made of lines wide enough to fill it.
	void drawTurtle(Point position, double heading, Color color) const;

	SDL_Renderer* renderer;
	const Turtle& turtle;
	Point center{}, view{viewWidth, viewHeight};
	double length = 0;
	SDL_Texture* canvas = nullptr;
	std::size_t finished = 0;
	double walked = 0;
	int width = 0, height = 0;
	double scale = 1;
};
}
