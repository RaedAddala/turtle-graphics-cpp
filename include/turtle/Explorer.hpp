#pragma once
#include <string>
#include <turtle/LSystem.hpp>

namespace turtle
{
/// Opens a window with the whole L-system, and adds detail while you zoom in, up to a billion times.
/// The turtle gives the heading, width, color and background. Without the symbol ', the colors of the system are spread
/// over what the window shows. The mouse and keys are those of show(). Returns the exit code for main.
int explore(const Turtle& turtle, const LSystem& system, const std::string& title);

/// Saves a flight as an animated GIF file, from the whole L-system into the point where it starts, until it is that
/// many times larger. The turtle and the largest zoom are those of explore().
int fly(const Turtle& turtle, const LSystem& system, const std::string& file, double seconds, double zoom,
        int width = 640);
}
