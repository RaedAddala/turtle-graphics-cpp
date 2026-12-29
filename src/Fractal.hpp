#pragma once
#include <initializer_list>
#include "Turtle.hpp"

// Moves forward by length in equal pieces, one after each turn; every level splits each piece the same way.
void fractal(Turtle& turtle, double length, std::initializer_list<double> turns, int level);
