#pragma once
#include <functional>
#include <string>
#include "Turtle.hpp"

namespace turtle
{
/// The view in turtle steps. Larger drawings are centered and zoomed out to fit.
constexpr int viewWidth = 1280, viewHeight = 720;

/// Returns how much of the drawing to paint, from 0 to 1. Restart is true at first and after a key press.
using Progress = std::function<double(bool restart)>;

/// Opens a window with the whole drawing, or with as much of it as progress says.
/// Esc closes the window and S saves the picture as title.png. Returns the exit code for main.
int show(const Turtle& turtle, const std::string& title, const Progress& progress = {});
}
