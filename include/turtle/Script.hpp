#pragma once
#include <functional>
#include <memory>
#include <string>
#include <turtle/LSystem.hpp>

struct lua_State;

namespace turtle
{
/// Runs Lua code that moves a turtle, such as "for i = 1, 4 do forward(100) right(90) end".
/// LANGUAGE.md lists the commands. The turtle has to exist as long as the script.
/// The command explore{...} calls the function that you give here, and does not exist without one.
using Script = std::shared_ptr<lua_State>;
Script script(Turtle& turtle, std::function<void(const LSystem&)> explore = {});

/// Returns what is wrong, or an empty text. What was drawn until then stays.
std::string run(const Script& script, const std::string& code);

/// Returns whether only the end of the code is missing, so that more has to follow.
bool unfinished(const Script& script, const std::string& code);
}
