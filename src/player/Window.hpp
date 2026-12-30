#pragma once
#include <functional>
#include "Turtle.hpp"

// Returns how much of the drawing to paint, from 0 to 1. Restart is true at first and after a key press.
using Progress = std::function<double(bool restart)>;

// Shows the drawing until Esc or the window is closed. S saves it as title.png. Returns the exit code for main.
int show(const Turtle& turtle, const char* title, const Progress& progress = {});
