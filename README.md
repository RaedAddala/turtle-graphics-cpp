# Turtle Graphics

[![CI](https://github.com/RaedAddala/turtle-graphics-cpp/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/RaedAddala/turtle-graphics-cpp/actions/workflows/ci.yml)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)
![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)
![SDL3](https://img.shields.io/badge/SDL-3-blue)

A small turtle graphics library in C++20 and [SDL3](https://www.libsdl.org/), modelled on
[Python's turtle](https://docs.python.org/3/library/turtle.html). You move a turtle, and it draws a line behind it.

![A Koch snowflake drawn by the turtle](docs/snowflake.png)

```cpp
#include "Fractal.hpp"
#include "Player.hpp"

int main()
{
    Turtle turtle{.position = {-250, 145}, .width = 2};
    for (int side = 0; side < 3; ++side)
    {
        fractal(turtle, 500, {0, 60, -120, 60}, 4);
        turtle.right(120);
    }
    return play(turtle, "Koch snowflake", 5);
}
```

## Build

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
| `position`, `heading` | Where it is and where it looks; setting them draws nothing |
| `width`, `color`, `penDown` | How it draws the next lines; `penDown = false` moves without drawing |

`show(turtle, title)`, from `Window.hpp`, opens the window with the whole drawing. `play(turtle, title, seconds)`, from
`Player.hpp`, draws it line by line over that time. The 1280 × 720 steps around (0, 0) always fit in the window.

| Key | |
| --- | --- |
| Esc | Closes the window |
| S | Saves the picture as `<title>.png` in the current folder, replacing an older one |
| Any other key | Plays the animation again |

`fractal(turtle, length, turns, level)` draws a line made of equal pieces, one after each turn. Each level replaces
every piece with the whole shape again. Try `{45, -90}` with level 12 for the Lévy C curve.

To add a drawing, put it in `examples/` and add two lines to `CMakeLists.txt`:

```cmake
add_executable(square examples/Square.cpp)
target_link_libraries(square PRIVATE fractal player)
```

## Code

Each folder in `src/` is a library that sees only the ones it uses.

| Library | Work | Uses |
| --- | --- | --- |
| `turtle` | Moves the turtle and stores its lines | |
| `fractal` | Draws fractals with a turtle | `turtle` |
| `player` | Opens the window, paints the lines and animates them | `turtle`, SDL3 |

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
