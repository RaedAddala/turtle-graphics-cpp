#include "../src/explorer/Explorer.hpp"
#include <SDL3/SDL.h>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <isocline.h>
#include <lua.h>
#include <lauxlib.h>
#include <numeric>
#include <thread>
#include <turtle/Player.hpp>
#include <turtle/Script.hpp>
#include <utility>
using namespace turtle;

extern "C" void restoreTerminal(void);

/// The terminal has its own thread and its own turtle. The window shows a copy, which changes after each input.
struct Program
{
	Turtle turtle, shown;
	Scene scene = animate(shown, 0), explored{};
	std::vector<std::string> typed;
	std::deque<std::pair<Turtle, std::size_t>> earlier; // the turtle before each change, and the input that made it
	bool undone = false;
};

/// SDL wants the first thread to do everything with windows and pictures.
static void onFirstThread(auto work)
{
	SDL_RunOnMainThread([](void* data) { (*static_cast<decltype(work)*>(data))(); }, &work, true);
}

static Program& programOf(lua_State* lua)
{
	return *static_cast<Program*>(lua_touserdata(lua, lua_upvalueindex(1)));
}

static int undo(lua_State* lua)
{
	Program& program = programOf(lua);
	if (program.earlier.empty()) return luaL_error(lua, "there is nothing to undo");
	program.turtle = std::move(program.earlier.back().first);
	program.typed[program.earlier.back().second].clear();
	program.earlier.pop_back();
	program.typed.back().clear();
	program.undone = true;
	return 0;
}

static int save(lua_State* lua)
{
	Program& program = programOf(lua);
	const std::string file = luaL_checkstring(lua, 1);
	const double seconds = luaL_optnumber(lua, 2, 5);
	program.typed.back().clear(); // or a saved script would save again
	if (file.ends_with(".lua"))
	{
		const std::string code = std::accumulate(program.typed.begin(), program.typed.end(), std::string());
		if (code.find(file.substr(file.find_last_of("/\\") + 1)) != std::string::npos)
			return luaL_error(lua, "this drawing runs %s: choose another name", file.c_str());
		const bool saved = SDL_SaveFile(file.c_str(), code.data(), code.size());
		SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	}
	else
		onFirstThread([&]
		              { file.ends_with(".gif") ? record(program.turtle, file, seconds) : save(program.turtle, file); });
	return 0;
}

static int help(lua_State*)
{
	std::puts(R"(forward(100) fd    back(100) bk      left(90) lt       right(90) rt
setpos(50, -20)    setheading(90)    home()            circle(50)        dot(10)
penup() pu         pendown() pd      width(3)          color(255, 0, 0)  bgcolor(0, 0, 0)
hideturtle() ht    showturtle() st   clear()           color("red")      fade{...}
pos()              heading()         lsystem{...}      explore{...}
undo()             save("tree.png")  save("tree.lua")  dofile("tree.lua")

for i = 1, 4 do forward(100) right(90) end

Tab completes a command, F1 shows all keys and Ctrl+D closes the program.
https://github.com/RaedAddala/turtle-graphics-cpp/blob/master/LANGUAGE.md explains everything.)");
	return 0;
}

static constexpr luaL_Reg commands[] = {{"undo", undo}, {"save", save}, {"help", help}, {}};

static void enter(Program& program, const Script& lua, const std::string& code)
{
	program.typed.push_back(code);
	program.undone = false;
	program.explored = {};
	const std::string problem = run(lua, code);
	if (!problem.empty())
	{
		std::puts(problem.c_str());
		program.typed.back().clear();
	}
	if (program.turtle == program.shown) return;
	if (!program.undone) program.earlier.emplace_back(program.shown, program.typed.size() - 1);
	std::size_t lines = 0;
	for (const auto& [turtle, input] : program.earlier)
		lines += turtle.lines.size();
	for (; lines > 5'000'000; program.earlier.pop_front())
		lines -= program.earlier.front().first.lines.size();

	onFirstThread([&] { change(program.scene, program.shown, program.turtle, program.explored); });
}

static void complete(ic_completion_env_t* completions, const char* text)
{
	const auto add = [](ic_completion_env_t* completions, const char* word)
	{
		auto* lua = static_cast<lua_State*>(ic_completion_arg(completions));
		lua_pushglobaltable(lua);
		for (lua_pushnil(lua); lua_next(lua, -2); lua_pop(lua, 1))
			if (lua_type(lua, -2) == LUA_TSTRING && std::string(lua_tostring(lua, -2)).starts_with(word))
				ic_add_completion(completions, lua_tostring(lua, -2));
		lua_pop(lua, 1);
	};
	ic_complete_word(completions, text, add, nullptr);
}

static void readTerminal(Program& program, const std::string& file)
{
	const auto explore = [&](const LSystem& system) { program.explored = explorerScene(program.turtle, system); };
	const Script lua = script(program.turtle, explore);
	lua_pushglobaltable(lua.get());
	lua_pushlightuserdata(lua.get(), &program);
	luaL_setfuncs(lua.get(), commands, 1);
	lua_settop(lua.get(), 0);

	ic_set_history(nullptr, -1);
	ic_enable_brace_insertion(false);
	ic_set_default_completer(complete, lua.get());
#ifdef SIGHUP
	std::signal(SIGHUP, SIG_DFL); // isocline would keep running after the terminal has closed
#endif
	if (!file.empty()) enter(program, lua, "dofile[==[" + file + "]==]\n");

	std::string code;
	using Text = std::unique_ptr<char, decltype(&ic_free)>;
	while (const Text line{ic_readline(code.empty() ? "turtle" : "......"), ic_free})
	{
		code += line.get() + std::string("\n");
		if (code == "\n" || code.ends_with("\n\n\n")) // two empty lines give up an unfinished input
			code.clear();
		else if (!unfinished(lua, code))
			enter(program, lua, std::exchange(code, {}));
	}
	SDL_Event quit{.type = SDL_EVENT_QUIT};
	SDL_PushEvent(&quit);
}

int main(int count, char** inputs)
{
	static Program program;
	SDL_Init(SDL_INIT_VIDEO); // before the terminal starts, so that Ctrl+C can close a long calculation
	std::thread(readTerminal, std::ref(program), count > 1 ? inputs[1] : "").detach();
	const int code = run("Turtle", program.scene);
	restoreTerminal();
	std::fflush(stdout);
	std::_Exit(code); // the terminal may still be waiting for input
}
