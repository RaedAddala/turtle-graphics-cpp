#pragma once
#include <initializer_list>
#include "Turtle.hpp"

/// Draws a line of the given length as a fractal.
/// The line is made of equal pieces, one after each turn (in degrees). Every level replaces each piece with the whole
/// shape again; level 0 is a straight line. Draws nothing if the shape ends where it starts.
void fractal(Turtle& turtle, double length, std::initializer_list<double> turns, int level);
