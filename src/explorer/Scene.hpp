#pragma once
#include "../player/Window.hpp"
#include <turtle/LSystem.hpp>

namespace turtle
{
/// The whole L-system, which starts at (0, 0).
Scene explorerScene(const Turtle& turtle, const LSystem& system);
}
