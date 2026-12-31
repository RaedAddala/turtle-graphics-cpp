#pragma once
#include <string>
#include <turtle/Turtle.hpp>

namespace turtle
{
/// Opens a window with the whole drawing.
/// Esc closes the window and S saves the picture as title.png. Returns the exit code for main.
int show(const Turtle& turtle, const std::string& title);

/// Opens a window and draws the lines one by one, over that many seconds.
/// The keys are those of show(), and any other key starts again. Returns the exit code for main.
int play(const Turtle& turtle, const std::string& title, double seconds);
}
