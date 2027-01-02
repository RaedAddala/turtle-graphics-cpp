#include "../src/explorer/Explorer.hpp"
#include <SDL3/SDL.h>
#include <emscripten.h>
#include <turtle/Player.hpp>
#include <turtle/Script.hpp>
using namespace turtle;

static Turtle shown;
static Scene scene = animate(shown, 0);

/// Starts a new drawing and returns what is wrong with the code.
extern "C" EMSCRIPTEN_KEEPALIVE const char* drawCode(const char* code)
{
	static std::string problem;
	Turtle turtle;
	Scene explored{};
	problem = run(script(turtle, [&](const LSystem& system) { explored = explorerScene(turtle, system); }), code);
	shown.lines.clear(); // so that all of it is drawn again
	change(scene, shown, turtle, explored);
	return problem.c_str();
}

extern "C" EMSCRIPTEN_KEEPALIVE int saveFile(const char* name)
{
	const std::string file = name;
	return file.ends_with(".gif") ? record(shown, file, 5, 480) : save(shown, file);
}

int main()
{
	SDL_SetHint(SDL_HINT_EMSCRIPTEN_KEYBOARD_ELEMENT, "#none"); // the keys belong to the text
	return run("Turtle", scene);
}
