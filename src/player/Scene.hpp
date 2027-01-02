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

/// Shows another drawing in the open window, and draws its new lines at 2000 steps per second, for 8 seconds at most.
/// The scene of an explored L-system takes the place of that animation.
void change(Scene& scene, Turtle& shown, const Turtle& turtle, const Scene& explored);

int run(const std::string& title, const Scene& scene);

/// Saves an animation as GIF, and zooms in around (0, 0) until the picture is that many times larger.
/// Returns the exit code for main.
int saveGif(const Scene& scene, const std::string& file, double seconds, double zoom, int width);

/// Also frees the picture.
bool savePicture(SDL_Surface* picture, const std::string& file);
}
