#pragma once
#include <string>
#include <turtle/Turtle.hpp>

namespace turtle
{
/// Opens a window with the whole drawing.
/// The wheel zooms and dragging moves the drawing. Esc closes the window and S saves the picture as title.png.
/// Returns the exit code for main.
int show(const Turtle& turtle, const std::string& title);

/// Opens a window and draws the lines one by one, over that many seconds.
/// The mouse and keys are those of show(), and any other key starts again. Returns the exit code for main.
int play(const Turtle& turtle, const std::string& title, double seconds);

/// Saves the whole drawing as a PNG file, without opening a window. The width is in pixels, from 16 to 16384,
/// and the picture has the shape of the window. Returns the exit code for main.
int save(const Turtle& turtle, const std::string& file, int width = 1280);
}
