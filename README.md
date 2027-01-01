# Turtle Graphics

[![CI](https://github.com/RaedAddala/turtle-graphics-cpp/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/RaedAddala/turtle-graphics-cpp/actions/workflows/ci.yml)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)
![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)
![SDL3](https://img.shields.io/badge/SDL-3-blue)

A small turtle graphics library in C++20 and [SDL3](https://www.libsdl.org/), modelled on
[Python's turtle](https://docs.python.org/3/library/turtle.html). You move a turtle, and it draws a line behind it.

<p>
  <img src="docs/drawing.png" width="49%" alt="The turtle drawing the fourth arm of a snowflake">
  <img src="docs/snowflake.png" width="49%" alt="The finished snowflake">
</p>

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

This program draws the dragon curve [below](#l-systems). [examples/Snowflake.cpp](examples/Snowflake.cpp) draws the
snowflake with turtle commands alone.

## Build

The [releases](https://github.com/RaedAddala/turtle-graphics-cpp/releases) have the finished examples for Windows, Linux
and macOS. To build them yourself, read on.

You need [CMake](https://cmake.org/download/) 3.28 or newer, [Ninja](https://ninja-build.org/),
[Git](https://git-scm.com/) and a C++20 compiler. CMake downloads SDL3 and links it statically, so there is nothing else
to install on Windows.

On Ubuntu 24.04 or Debian 13:

```sh
sudo apt install build-essential cmake git ninja-build libx11-dev libxext-dev libxcursor-dev libxi-dev \
    libxrandr-dev libxfixes-dev libxss-dev libgl1-mesa-dev
```

Then, on every system:

```sh
cmake --preset default
cmake --build --preset default
./build/snowflake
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
| Wheel | Zooms in up to 1000 times, and out again |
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
`colors` belong to the system, like its angle; [the tree](examples/Tree.cpp) uses all three.

`explore(turtle, system, title)`, from `turtle/Explorer.hpp`, needs no length or level: it shows the whole fractal and
adds detail while you zoom in, up to a billion times. [This example](examples/Explore.cpp) explores the Lévy curve.
Lines that never get finer, like the trunk of the tree, end the zoom earlier.

### Animations

<p>
  <img src="docs/drawing.webp" width="49%" alt="The turtle drawing the dragon curve">
  <img src="docs/flight.webp" width="49%" alt="A flight into the Koch snowflake, until it is a million times larger">
</p>

Both functions are in `turtle/Recorder.hpp` and save an animated `.webp` or `.gif` file without opening a window.
[examples/Record.cpp](examples/Record.cpp) made the two above.

| Function | |
| --- | --- |
| `record(turtle, file, seconds, width = 640)` | Saves the turtle drawing its lines, like `play` |
| `fly(turtle, system, file, seconds, zoom, width = 640)` | Flies into the start of an L-system, until it is `zoom` times larger |

<p>
  <img src="docs/koch.png" width="32%" alt="Six Koch snowflakes inside each other">
  <img src="docs/dragon.png" width="32%" alt="The dragon curve">
  <img src="docs/sierpinski.png" width="32%" alt="The Sierpiński triangle">
  <img src="docs/hilbert.png" width="32%" alt="The Hilbert curve">
  <img src="docs/plant.png" width="32%" alt="A plant with branches">
  <img src="docs/cantor.png" width="32%" alt="The first six levels of the Cantor set">
  <img src="docs/tree.png" width="32%" alt="A tree that gets thinner and greener towards its twigs">
  <img src="docs/gosper.png" width="32%" alt="The Gosper curve">
  <img src="docs/levy.png" width="32%" alt="The Lévy curve">
  <img src="docs/lakes.png" width="32%" alt="Square islands and lakes of several sizes">
</p>

| Example | Axiom | Rules | Angle |
| --- | --- | --- | --- |
| [Koch snowflake](examples/Koch.cpp) | `F--F--F` | `F → F+F--F+F` | 60° |
| [Dragon curve](examples/Dragon.cpp) | `FX` | `X → X+YF+`, `Y → -FX-Y` | 90° |
| [Sierpiński triangle](examples/Sierpinski.cpp) | `YF` | `X → YF+XF+Y`, `Y → XF-YF-X` | 60° |
| [Hilbert curve](examples/Hilbert.cpp) | `X` | `X → +YF-XFX-FY+`, `Y → -XF+YFY+FX-` | 90° |
| [Plant](examples/Plant.cpp) | `X` | `X → F+[['!X]-'!X]-F[-F'!X]+'!X`, `F → FF` | 25° |
| [Cantor set](examples/Cantor.cpp) | `F` | `F → FGF`, `G → GGG` | |
| [Tree](examples/Tree.cpp) | `X` | `X → F[+@!'X][-@!'X]` | 28° |
| [Gosper curve](examples/Gosper.cpp) | `FX` | `X → X+YF++YF-FX--FXFX-YF+`, `Y → -FX+YFYF++YF+FX--FX-Y` | 60° |
| [Lévy curve](examples/Levy.cpp) | `F` | `F → +F--F+` | 45° |
| [Islands and lakes](examples/Lakes.cpp) | `F+F+F+F` | `F → F+G-FF+F+FF+FG+FF-G+FF-F-FF-FG-FFF`, `G → GGGGGG` | 90° |

To learn more, watch [The Coding Train's video](https://www.youtube.com/watch?v=f6ra024-ASY) or read
[The Algorithmic Beauty of Plants](http://algorithmicbotany.org/papers/abop/abop.pdf).

### Your own drawings

Put the drawing in `examples/` and add its name to the list in `CMakeLists.txt`. The program gets the same name in
lowercase.

To draw from your own CMake project, add this to its `CMakeLists.txt`:

```cmake
include(FetchContent)
FetchContent_Declare(turtle-graphics
    GIT_REPOSITORY https://github.com/RaedAddala/turtle-graphics-cpp.git
    GIT_TAG v2.0)
FetchContent_MakeAvailable(turtle-graphics)
target_link_libraries(my_program PRIVATE turtle::lsystem turtle::player)
```

For `turtle::recorder`, add `set(TURTLE_RECORDER ON)` before `FetchContent_MakeAvailable`. It also downloads
[SDL_image](https://github.com/libsdl-org/SDL_image).

## Code

The headers for your programs are in `include/turtle/`. Each folder in `src/` is a library that sees only the ones it
uses. [ARCHITECTURE.md](ARCHITECTURE.md) explains how they work.

| Library | Work | Uses |
| --- | --- | --- |
| `turtle::core` | Moves the turtle and stores its lines | |
| `turtle::lsystem` | Draws fractals from L-systems | `turtle::core` |
| `turtle::player` | Opens the window, paints the lines and animates them | `turtle::core`, SDL3 |
| `turtle::explorer` | Adds detail to L-systems while you zoom | `turtle::lsystem`, `turtle::player` |
| `turtle::recorder` | Saves animations | `turtle::explorer`, `turtle::player`, SDL3, SDL_image |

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
