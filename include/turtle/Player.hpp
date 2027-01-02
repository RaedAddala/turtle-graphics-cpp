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

/// Saves the whole drawing without opening a window, as an SVG file if the name ends with .svg and otherwise as PNG.
/// SVG stays sharp at any size. The width is in pixels, from 16 to 16384,
/// and the picture has the shape of the window. Returns the exit code for main.
int save(const Turtle& turtle, const std::string& file, int width = 1280);

/// Saves the turtle drawing its lines one by one, as an animated GIF file. The width is that of save().
int record(const Turtle& turtle, const std::string& file, double seconds, int width = 640);
}
