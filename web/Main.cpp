#include "../src/player/Scene.hpp"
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
	problem = run(script(turtle), code);
	shown.lines.clear(); // so that all of it is drawn again
	change(scene, shown, turtle);
	return problem.c_str();
}

extern "C" EMSCRIPTEN_KEEPALIVE int saveFile(const char* file)
{
	return save(shown, file);
}

int main()
{
	SDL_SetHint(SDL_HINT_EMSCRIPTEN_KEYBOARD_ELEMENT, "#none"); // the keys belong to the text
	return run("Turtle", scene);
}
