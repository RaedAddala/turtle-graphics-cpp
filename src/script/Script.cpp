#include <turtle/Script.hpp>
#include <algorithm>
#include <cmath>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>

namespace turtle
{
struct Host
{
	Turtle& turtle;
	std::function<void(const LSystem&)> explore;
};

static Host& hostOf(lua_State* lua)
{
	return **static_cast<Host**>(lua_getextraspace(lua));
}

static Turtle& turtleOf(lua_State* lua)
{
	return hostOf(lua).turtle;
}

static double number(lua_State* lua, int input)
{
	const double value = luaL_checknumber(lua, input);
	luaL_argcheck(lua, std::isfinite(value), input, "the number is too large");
	return value;
}

static Color color(lua_State* lua, int first = 1)
{
	static const std::map<std::string, Color> names{
		{"black", {0, 0, 0}},      {"white", {255, 255, 255}}, {"gray", {128, 128, 128}}, {"red", {255, 0, 0}},
		{"orange", {255, 165, 0}}, {"yellow", {255, 255, 0}},  {"green", {0, 128, 0}},    {"blue", {0, 0, 255}},
		{"purple", {128, 0, 128}}, {"pink", {255, 192, 203}},  {"brown", {165, 42, 42}}};
	const auto name = names.find(lua_type(lua, first) == LUA_TSTRING ? lua_tostring(lua, first) : "");
	if (name != names.end()) return name->second;
	if (lua_istable(lua, first))
	{
		for (int i = 1; i <= 3; ++i)
			lua_geti(lua, first, i);
		first = lua_gettop(lua) - 2;
	}
	const auto shade = [&](int input)
	{
		if (!lua_isnumber(lua, input))
			luaL_error(lua, "a color is a name such as \"red\", or three numbers from 0 to 255");
		return std::uint8_t(std::clamp(number(lua, input), 0.0, 255.0));
	};
	return {shade(first), shade(first + 1), shade(first + 2)};
}

static int drawn(lua_State* lua)
{
	return turtleOf(lua).lines.size() > 1'000'000 ? luaL_error(lua, "the drawing has too many lines") : 0;
}

/// Reads a table such as {{255, 120, 0}, "red"} from the top of the stack.
static std::vector<Color> colors(lua_State* lua)
{
	std::vector<Color> result;
	const int table = lua_gettop(lua);
	for (lua_Integer i = 1; lua_geti(lua, table, i) != LUA_TNIL; ++i, lua_settop(lua, table))
		result.push_back(color(lua, table + 1));
	return result;
}

static int fadeLines(lua_State* lua)
{
	luaL_checktype(lua, 1, LUA_TTABLE);
	lua_settop(lua, 1);
	fade(turtleOf(lua), colors(lua));
	return 0;
}

static bool has(lua_State* lua, const char* name, int type)
{
	const int found = lua_getfield(lua, 1, name);
	if (found != type && found != LUA_TNIL)
		luaL_error(lua, "%s has to be a %s, not a %s", name, lua_typename(lua, type), lua_typename(lua, found));
	return found == type;
}

static double size(lua_State* lua, const char* name, double usual)
{
	const double value = has(lua, name, LUA_TNUMBER) ? lua_tonumber(lua, -1) : usual;
	return std::isfinite(value) ? value : luaL_error(lua, "%s is too large", name);
}

static LSystem readSystem(lua_State* lua)
{
	luaL_checktype(lua, 1, LUA_TTABLE);
	LSystem system;
	system.angle = size(lua, "angle", 0);
	system.shorter = size(lua, "shorter", system.shorter);
	system.thinner = size(lua, "thinner", system.thinner);
	if (has(lua, "axiom", LUA_TSTRING)) system.axiom = lua_tostring(lua, -1);
	if (has(lua, "colors", LUA_TTABLE)) system.colors = colors(lua);
	if (has(lua, "rules", LUA_TTABLE))
		for (lua_pushnil(lua); lua_next(lua, -2); lua_pop(lua, 1))
		{
			if (lua_type(lua, -2) != LUA_TSTRING || lua_rawlen(lua, -2) != 1 || lua_type(lua, -1) != LUA_TSTRING)
				luaL_error(lua, "a rule needs a symbol and a text, such as F = \"F+F\"");
			system.rules[*lua_tostring(lua, -2)] = lua_tostring(lua, -1);
		}
	return system;
}

static int lsystem(lua_State* lua)
{
	const LSystem system = readSystem(lua);
	const double length = size(lua, "length", 10), level = size(lua, "level", 5);
	if (level < 0 || level > 100) luaL_error(lua, "level has to be from 0 to 100");

	const bool drew = draw(turtleOf(lua), system, length, int(level), 2'000'000);
	if (!drew) luaL_error(lua, "the drawing has too many lines");
	return drawn(lua);
}

static int exploreSystem(lua_State* lua)
{
	hostOf(lua).explore(readSystem(lua));
	return drawn(lua);
}

static int position(lua_State* lua)
{
	lua_pushnumber(lua, turtleOf(lua).position.real());
	lua_pushnumber(lua, turtleOf(lua).position.imag());
	return 2;
}

static constexpr luaL_Reg commands[] = {
	{"forward", [](lua_State* lua) { return turtleOf(lua).forward(number(lua, 1)), drawn(lua); }},
	{"back", [](lua_State* lua) { return turtleOf(lua).forward(-number(lua, 1)), drawn(lua); }},
	{"left", [](lua_State* lua) { return turtleOf(lua).left(number(lua, 1)), 0; }},
	{"right", [](lua_State* lua) { return turtleOf(lua).right(number(lua, 1)), 0; }},
	{"setpos", [](lua_State* lua) { return turtleOf(lua).goTo({number(lua, 1), number(lua, 2)}), drawn(lua); }},
	{"setheading", [](lua_State* lua) { return turtleOf(lua).heading = number(lua, 1), 0; }},
	{"pos", position},
	{"heading", [](lua_State* lua) { return lua_pushnumber(lua, turtleOf(lua).heading), 1; }},
	{"home", [](lua_State* lua) { return turtleOf(lua).home(), drawn(lua); }},
	{"circle",
     [](lua_State* lua) { return turtleOf(lua).circle(number(lua, 1), luaL_opt(lua, number, 2, 360)), drawn(lua); }},
	{"dot", [](lua_State* lua) { return turtleOf(lua).dot(number(lua, 1)), drawn(lua); }},
	{"penup", [](lua_State* lua) { return turtleOf(lua).penDown = false, 0; }},
	{"pendown", [](lua_State* lua) { return turtleOf(lua).penDown = true, 0; }},
	{"width", [](lua_State* lua) { return turtleOf(lua).width = number(lua, 1), 0; }},
	{"color", [](lua_State* lua) { return turtleOf(lua).color = color(lua), 0; }},
	{"bgcolor", [](lua_State* lua) { return turtleOf(lua).background = color(lua), 0; }},
	{"hideturtle", [](lua_State* lua) { return turtleOf(lua).visible = false, 0; }},
	{"showturtle", [](lua_State* lua) { return turtleOf(lua).visible = true, 0; }},
	{"clear", [](lua_State* lua) { return turtleOf(lua).lines.clear(), 0; }},
	{"fade", fadeLines},
	{"lsystem", lsystem},
	{},
};

Script script(Turtle& turtle, std::function<void(const LSystem&)> explore)
{
	const auto host = std::make_shared<Host>(Host{turtle, std::move(explore)});
	const Script script(luaL_newstate(), [host](lua_State* lua) { lua_close(lua); });
	lua_State* lua = script.get();
	*static_cast<Host**>(lua_getextraspace(lua)) = host.get();
	luaL_requiref(lua, LUA_MATHLIBNAME, luaopen_math, 1);
	luaL_requiref(lua, LUA_GNAME, luaopen_base, 1);
	luaL_setfuncs(lua, commands, 0);
	if (host->explore) lua_register(lua, "explore", exploreSystem);
	run(script, "fd, bk, lt, rt, seth = forward, back, left, right, setheading "
	            "pu, pd, ht, st = penup, pendown, hideturtle, showturtle "
	            "math.randomseed(1)"); // the same code always draws the same picture
	return script;
}

std::string run(const Script& script, const std::string& code)
{
	lua_State* lua = script.get();
	const auto stop = [](lua_State* running, lua_Debug*)
	{
		lua_sethook(running, lua_gethook(running), LUA_MASKCOUNT, 1); // or pcall could go on
		luaL_error(running, "this takes too long");
	};
	lua_sethook(lua, stop, LUA_MASKCOUNT, 100'000'000);
	const bool failed = luaL_loadbuffer(lua, code.data(), code.size(), "=input") || lua_pcall(lua, 0, 0, 0);
	const char* problem = failed ? lua_tostring(lua, -1) : "";
	const std::string result = problem ? problem : "unknown error";
	lua_settop(lua, 0);
	return result;
}

bool unfinished(const Script& script, const std::string& code)
{
	lua_State* lua = script.get();
	const bool failed = luaL_loadbuffer(lua, code.data(), code.size(), "=input");
	const bool open = failed && std::string(lua_tostring(lua, -1)).ends_with("<eof>");
	lua_settop(lua, 0);
	return open;
}
}
