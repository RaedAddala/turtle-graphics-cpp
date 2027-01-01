#pragma once
#include "Painter.hpp"
#include <functional>
#include <string>

struct SDL_Surface;

namespace turtle
{
/// Paints the picture some seconds after the start. Returns whether it still changes.
using Frame = std::function<bool(Painter& painter, double seconds, bool withTurtle)>;

/// Opens a window and shows frames until it is closed. Returns the exit code.
int run(const std::string& title, const Frame& frame);

bool savePicture(SDL_Surface* picture, const std::string& file);
}
