#pragma once
#include "../player/Scene.hpp"
#include <turtle/LSystem.hpp>

namespace turtle
{
/// Replaces the lines of the turtle by the whole L-system, and returns a scene that adds detail while you zoom in.
Scene explorerScene(Turtle& turtle, const LSystem& system);
}
