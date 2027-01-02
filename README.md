# Turtle Graphics

[![CI](https://github.com/RaedAddala/turtle-graphics-cpp/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/RaedAddala/turtle-graphics-cpp/actions/workflows/ci.yml)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)
![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)
![SDL3](https://img.shields.io/badge/SDL-3-blue)

Turtle graphics in C++20 and [SDL3](https://www.libsdl.org/), modelled on
[Python's turtle](https://docs.python.org/3/library/turtle.html). You move a turtle, and it draws a line behind it: in the
browser, in the terminal or from your own C++ program.

**[Draw in the browser](https://raedaddala.github.io/turtle-graphics-cpp/)**, without installing anything. The address of
the page is a link to your drawing.

<a href="https://raedaddala.github.io/turtle-graphics-cpp/"><img src="docs/page.png" alt="The web page: the code of the dragon curve, its drawing and the other examples"></a>

## The turtle program

Start `turtle` and type. The window draws along:

```lua
turtle> for i = 1, 5 do forward(200) right(144) end
turtle> color(250, 110, 80) circle(60)
turtle> undo()
turtle> save("star.png")
```

The commands are written in [Lua](https://www.lua.org/), a small programming language. `help()` lists them, and
[LANGUAGE.md](LANGUAGE.md) explains everything. `turtle examples/snowflake.lua` draws one of the [examples](#l-systems):

<p>
  <img src="docs/drawing.png" width="49%" alt="The turtle drawing the fourth arm of a snowflake">
  <img src="docs/snowflake.png" width="49%" alt="The finished snowflake">
</p>

The [releases](https://github.com/RaedAddala/turtle-graphics-cpp/releases) have the program for Windows, Linux and
macOS, together with the example scripts. It isn't signed, so your system may block the first start. On Windows, choose
"More info" and then "Run anyway". On macOS, [allow it](https://support.apple.com/en-us/102445) in the settings under
Privacy & Security, with "Open Anyway".

## The library

```cpp
#include <turtle/LSystem.hpp>
#include <turtle/Player.hpp>
using namespace turtle;

int main()
{
    const LSystem dragon{"FX", {{'X', "X+YF+"}, {'Y', "-FX-Y"}}, 90};
    Turtle turtle{.heading = 90, .width = 7, .background = {12, 18, 38}};
    draw(turtle, dragon, 7, 14);
    fade(turtle, {{255, 225, 120}, {250, 110, 80}, {190, 50, 140}, {90, 60, 200}});
    return play(turtle, "Dragon curve", 8);
}
```

This program draws the dragon curve [below](#l-systems). As a script, it has [six lines](examples/dragon.lua).

## Build

You need [CMake](https://cmake.org/download/) 3.28 or newer, [Ninja](https://ninja-build.org/),
[Git](https://git-scm.com/) and a C++20 compiler. CMake downloads SDL3 and the other libraries and links them
statically, so there is nothing else to install on Windows.

On Ubuntu 24.04 or Debian 13:

```sh
sudo apt install build-essential cmake git ninja-build libx11-dev libxext-dev libxcursor-dev libxi-dev \
    libxrandr-dev libxfixes-dev libxss-dev libgl1-mesa-dev
```

Then, on every system:

```sh
cmake --preset default
cmake --build --preset default
./build/turtle
```

With Visual C++, run these in the x64 Native Tools Command Prompt. [GitHub Actions](.github/workflows/ci.yml) builds
every change with GCC, Clang, Visual C++, MinGW-w64 and Apple Clang.

## Use

(0, 0) is the center of the window and y points up. Angles are in degrees, counter-clockwise, and 0 is east.

| Turtle | |
| --- | --- |
| `forward(distance)` | Moves ahead; a negative distance moves back |
| `left(degrees)`, `right(degrees)` | Turns |
| `goTo({x, y})` | Moves to a point |
| `lookAt({x, y})` | Turns towards a point |
| `home()` | Moves back to the center and turns east |
| `circle(radius, extent = 360)` | Draws a circle, or part of one, around a point on its left; a negative radius goes right |
| `dot(size)` | Draws a filled circle where it is, even with the pen up |
| `position`, `heading` | Where it is and where it looks; setting them draws nothing |
| `width`, `color`, `penDown` | How it draws the next lines; `penDown = false` moves without drawing |
| `visible` | `visible = false` hides the arrow that shows the turtle |
| `background` | The color behind the drawing |
| `lines` | Its moves so far, also those with the pen up; `lines.clear()` forgets them without moving it |

`show(turtle, title)` opens the window with the whole drawing. `play(turtle, title, seconds)` draws it line by line over
that time, always at the same speed. The window shows 1280 × 720 steps around (0, 0). A drawing that does not fit is
centered and zoomed out. `save(turtle, "drawing.png", width)` saves the picture without opening a window; without a
width, it is 1280 pixels wide. With a name like `drawing.svg`, it saves an SVG, which stays sharp at any size.

| Key or mouse | |
| --- | --- |
| Wheel, or two fingers in the browser | Zooms in up to 1000 times, and out again |
| Drag | Moves the drawing |
| Double-click | Zooms in |
| Esc | Closes the window |
| S | Saves the picture without the turtle as `<title>.png` in the current folder, replacing an older one |
| Any other key | Shows the whole drawing and plays the animation again |

Everything is in `namespace turtle`. `mix(first, second, share)` blends two colors, and
`fade(turtle, {first, second, ...})` colors the whole drawing from its start to its end.

### L-systems

An L-system describes a fractal as text. It starts with an axiom, and at every level its rules replace symbols with more
text. The turtle then follows the result:

| Symbol | Action |
| --- | --- |
| `F` | Moves forward and draws a line |
| `G` | Moves forward without drawing |
| `+`, `-` | Turns left, turns right |
| `\|` | Turns around |
| `@` | Makes the next lines shorter: their length times `shorter` |
| `!` | Makes the next lines thinner: their width times `thinner` |
| `'` | Takes the next color from `colors`, until the last one |
| `[` | Saves the position, heading, length, width and color |
| `]` | Returns to what was saved last |

Any other letter does nothing by itself; it only helps to build the rules. `draw(turtle, system, length, level)`, from
`turtle/LSystem.hpp`, draws the fractal with lines of that length. `shorter`, `thinner` and
`colors` belong to the system, like its angle; [the tree](examples/tree.lua) uses all three.

`explore(turtle, system, title)`, from `turtle/Explorer.hpp`, needs no length or level: it shows the whole fractal and
adds detail while you zoom in, up to a billion times. In a script, this is
`explore{...}`, and [this one](examples/explore.lua) explores the Lévy curve, also in the browser. Lines that never get
finer, like the trunk of the tree, end the zoom earlier.

### Animations

<p>
  <img src="docs/drawing.gif" width="49%" alt="The turtle drawing the dragon curve">
  <img src="docs/flight.gif" width="49%" alt="A flight into the Koch snowflake, until it is a million times larger">
</p>

Two functions save an animated GIF file without opening a window. [examples/Record.cpp](examples/Record.cpp) made the
two above.

| Function | Header | |
| --- | --- | --- |
| `record(turtle, file, seconds, width = 640)` | `turtle/Player.hpp` | Saves the turtle drawing its lines, like `play` |
| `fly(turtle, system, file, seconds, zoom, width = 640)` | `turtle/Explorer.hpp` | Flies into the start of an L-system, until it is `zoom` times larger |

<p>
  <a href="examples/koch.lua"><img src="docs/koch.png" width="32%" alt="Six Koch snowflakes inside each other"></a>
  <a href="examples/dragon.lua"><img src="docs/dragon.png" width="32%" alt="The dragon curve"></a>
  <a href="examples/sierpinski.lua"><img src="docs/sierpinski.png" width="32%" alt="The Sierpiński triangle"></a>
  <a href="examples/hilbert.lua"><img src="docs/hilbert.png" width="32%" alt="The Hilbert curve"></a>
  <a href="examples/plant.lua"><img src="docs/plant.png" width="32%" alt="A plant with branches"></a>
  <a href="examples/cantor.lua"><img src="docs/cantor.png" width="32%" alt="The first six levels of the Cantor set"></a>
  <a href="examples/tree.lua"><img src="docs/tree.png" width="32%" alt="A tree that gets thinner and greener towards its twigs"></a>
  <a href="examples/gosper.lua"><img src="docs/gosper.png" width="32%" alt="The Gosper curve"></a>
  <a href="examples/levy.lua"><img src="docs/levy.png" width="32%" alt="The Lévy curve"></a>
  <a href="examples/lakes.lua"><img src="docs/lakes.png" width="32%" alt="Square islands and lakes of several sizes"></a>
  <a href="examples/snowflake.lua"><img src="docs/snowflake.png" width="18%" alt="A snowflake, drawn without an L-system"></a>
</p>

Each picture links to its script. To learn more, watch
[The Coding Train's video](https://www.youtube.com/watch?v=f6ra024-ASY) or read
[The Algorithmic Beauty of Plants](http://algorithmicbotany.org/papers/abop/abop.pdf).

### Your own drawings

A `.lua` file needs nothing else: `turtle drawing.lua` draws it. To draw from your own CMake project in C++, add this to
its `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(turtle-graphics
    GIT_REPOSITORY https://github.com/RaedAddala/turtle-graphics-cpp.git
    GIT_TAG v2.5
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(turtle-graphics)
target_link_libraries(my_program PRIVATE turtle::lsystem turtle::player)
```

## Code

The headers for your programs are in `include/turtle/`. Each folder in `src/` is a library that sees only the ones it
uses. `app/` is the `turtle` program, which reads the terminal with [isocline](https://github.com/daanx/isocline), and
`web/` is the page for the browser, built with [Emscripten](https://emscripten.org/).
[ARCHITECTURE.md](ARCHITECTURE.md) explains how they work.

| Library | Work | Uses |
| --- | --- | --- |
| `turtle::core` | Moves the turtle and stores its lines | |
| `turtle::lsystem` | Draws fractals from L-systems | `turtle::core` |
| `turtle::script` | Moves the turtle with Lua code | `turtle::lsystem`, Lua |
| `turtle::player` | Opens the window, paints the lines, animates them and saves pictures | `turtle::core`, SDL3, msf_gif |
| `turtle::explorer` | Adds detail to L-systems while you zoom | `turtle::lsystem`, `turtle::player` |

For a debug build that stops on memory errors and undefined behaviour, use the `sanitize` preset (GCC or Clang).

## History

I wrote the first version in February 2023 with Visual Studio 2019. In December 2026 I rewrote it with CMake, C++20 and
SDL3; the original is still in the [history](../../commits/master).

### The DLL story

That first version loaded SDL2 from a DLL, which had to sit next to the program. Otherwise Windows looks for it in the
folders of your `PATH`, and that went wrong for me:

> I have Nim installed on my system and apparently it uses `SDL2.dll` (the x86 version). So when I compiled, linked and
> started my x86 build, it worked. However, that wasn't the case for the x64 build, and it didn't show me the
> missing-DLL error, because the system always loaded the Nim DLL.
>
> I didn't find the problem until I checked the loaded DLLs and their paths (the Windows debugger is just so awesome).
> It turned out that I was using an x86 DLL with the x64 `.lib` file, which led to the conflict.

This is a gem that I found when I was trying to make sense of the error:
[CppCon 2017: "Everything You Ever Wanted to Know about DLLs"](https://www.youtube.com/watch?v=JPQWQfDhICA).

SDL is now linked statically, so this can't happen any more.

## License

[MIT](LICENSE)
