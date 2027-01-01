#pragma once
#include "Painter.hpp"
#include <functional>
#include <string>

struct SDL_Surface;

namespace turtle
{
/// Returns whether the picture still changes.
using Frame = std::function<bool(Painter& painter, const View& view, double seconds, bool withTurtle)>;

int run(const std::string& title, const View& home, double mostZoom, const Frame& frame);

/// Also frees the picture.
bool savePicture(SDL_Surface* picture, const std::string& file);
}
