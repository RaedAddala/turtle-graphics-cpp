#pragma once
#include "Painter.hpp"
#include <functional>
#include <string>

struct SDL_Surface;

namespace turtle
{
/// Returns whether the picture still changes.
using Frame = std::function<bool(Painter& painter, const View& view, double seconds, bool withTurtle)>;

/// Everything that a window or a recording shows.
struct Scene
{
	View home;
	double mostZoom;
	Frame frame;
};

/// Draws the lines one by one, but shows those before `first` at once.
Scene animate(const Turtle& turtle, double seconds, std::size_t first = 0);

/// Starts again after an SDL_EVENT_USER, so that the scene can change while the window is open.
int run(const std::string& title, const Scene& scene);

/// Paints pictures of a scene without a window. The caller frees them.
using Camera = std::function<SDL_Surface*(const View& view, double seconds, bool withTurtle)>;
Camera camera(const Scene& scene, int width);

bool validWidth(const std::string& file, int width);

/// Also frees the picture.
bool savePicture(SDL_Surface* picture, const std::string& file);
}
