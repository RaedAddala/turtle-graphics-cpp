#pragma once
#include <string>
#include <turtle/LSystem.hpp>

namespace turtle
{
/// Saves the turtle drawing its lines one by one, as an animated .webp or .gif file, without opening a window.
/// The width is in pixels, from 16 to 16384. Returns the exit code for main.
int record(const Turtle& turtle, const std::string& file, double seconds, int width = 640);

/// Saves a flight from the whole L-system into the point where it starts, until it is that many times larger.
/// The turtle and the largest zoom are those of explore().
int fly(const Turtle& turtle, const LSystem& system, const std::string& file, double seconds, double zoom,
        int width = 640);
}
