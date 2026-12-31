#pragma once
#include <string>
#include "Turtle.hpp"

namespace turtle
{
/// Opens a window and draws the lines one by one, over that many seconds.
/// Esc closes the window, S saves the picture as title.png and any other key starts again.
/// Returns the exit code for main.
int play(const Turtle& turtle, const std::string& title, double seconds);
}
