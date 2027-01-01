# Architecture

A turtle only collects lines. It doesn't know that there is a window, and the window doesn't know where the lines came
from. Everything else follows from this.

```text
include/turtle/    the headers for your programs
  Turtle.hpp         turtle::core
  LSystem.hpp        turtle::lsystem
  Player.hpp         turtle::player
  Explorer.hpp       turtle::explorer
  Recorder.hpp       turtle::recorder
src/
  turtle/            moves the turtle and stores its lines
  lsystem/           turns the text of an L-system into moves
  player/            shows the lines in a window, or saves them
  explorer/          finds the lines of an L-system that a view needs
  recorder/          saves animations
examples/          one program per drawing
docs/              the pictures of the README
```

## The libraries

```mermaid
flowchart TD
    examples[examples, your program] --> lsystem[turtle::lsystem]
    examples --> player[turtle::player]
    examples --> explorer[turtle::explorer]
    explorer --> lsystem
    explorer --> player
    lsystem --> core[turtle::core]
    player --> core
    player -.->|private| SDL3
    examples --> recorder[turtle::recorder]
    recorder --> explorer
    recorder --> player
    recorder -.->|private| SDL_image
```

An arrow means "uses". `turtle::lsystem` and `turtle::player` don't know each other: they meet only in the `Turtle` of
`turtle::core`, and in `turtle::explorer`, which needs both. SDL3 is private to the player, so no public header includes
it.

This is what happens in a program such as [the dragon curve](examples/Dragon.cpp):

```mermaid
sequenceDiagram
    participant program
    participant lsystem as turtle::lsystem
    participant turtle as Turtle
    participant player as turtle::player
    program->>lsystem: draw(turtle, dragon, 7, 14)
    lsystem->>turtle: adds to lines
    program->>turtle: fade(turtle, colors)
    program->>player: play(turtle, title, 8)
    player->>turtle: reads lines
    player-->>program: exit code, once the window is closed
```

All the lines exist before the window opens. `play` only decides how many of them to show at a given time. Only
`explore` works out its lines while the window is open.

Positions and lengths are in steps everywhere, with (0, 0) in the center and y pointing up. Only
`turtle::player` knows pixels.

## `turtle::core`

| Component | Work |
| --- | --- |
| `Point` | A position, as `std::complex<double>`: adding moves it and multiplying turns it |
| `Color`, `mix` | A color, and the blend of two |
| `Line` | One move, with the width, color and heading it had. Moves with the pen up are kept too, with `penDown = false` |
| `Turtle` | The state of the pen, and `lines`, all its moves so far |
| `fade` | Colors the finished lines from the first to the last |

Every command that moves ends in `goTo`, which adds the line: `forward` calls it directly and `circle` through many
short `forward`s. Only `dot` adds its line itself, because it has no length.

## `turtle::lsystem`

| Component | Work |
| --- | --- |
| `LSystem` | The axiom, the rules and the settings of the symbols |
| `Pen` | What the symbols change: position, heading, length, width and color. `Pen::apply` does the action of a symbol |
| `draw` | Adds the lines of an L-system to a turtle |

`draw` works in two parts:

1. It replaces every symbol that has a rule by its text, once per level.
2. It reads the final text and applies each symbol to a `Pen`. `[` puts the pen on a stack and `]` takes it back.

## `turtle::player`

| Component | File | Work |
| --- | --- | --- |
| `show`, `play`, `save` | `Player.cpp` | The public functions |
| `animate` | `Player.cpp` | Makes the `Scene` of a turtle: which lines are visible at a given time |
| `camera` | `Player.cpp` | Paints pictures of a `Scene` in memory, for `save` and the recorder |
| `saveSvg` | `Player.cpp` | Writes the lines as text, without `Painter` |
| `Frame` | `Window.hpp` | A function that paints one view at one moment, and returns whether the picture still changes |
| `run` | `Window.cpp` | Opens the window, calls the `Frame` and handles the mouse and the keys |
| `savePicture` | `Window.cpp` | Writes a PNG file |
| `Scene` | `Window.hpp` | The first view, the deepest zoom and the `Frame` |
| `View`, `fit` | `Painter.hpp` | The part of the drawing that the window shows, and the first one |
| `Painter` | `Painter.cpp` | Turns lines into triangles for SDL |

```mermaid
flowchart LR
    show --> play
    play --> run
    play --> animate
    save --> animate
    animate -->|makes| Frame
    run -->|calls| Frame
    Frame --> Painter
    run -->|stretch| Painter
    save --> savePicture
    run -->|S key| savePicture
```

`run` doesn't know turtles. It can show anything that comes as a `Scene`, and `explore` brings its own.

### One turn of the loop

```mermaid
flowchart TD
    start{Is the view moving and the drawing slow?}
    start -->|yes| stretch[Stretch the last picture]
    start -->|no| frame[Call the Frame]
    stretch --> present[Show it]
    frame --> present
    present --> wait[Wait for an event, or only look for one while something moves]
    wait --> handle[Mouse: change the view. Keys: close, save or start again]
    handle --> start
```

While nothing moves, `run` waits and the program uses no processor time. A drawing is slow if painting it last took more
than 10 ms. Its picture is stretched until the zoom has changed by a factor of 2 or the mouse has been still for 100 ms,
and then it is painted again.

### How a frame is painted

`Painter` keeps the finished lines on a canvas, a picture of the size of the window. So a frame of the animation costs
only its new lines, however long the drawing is:

1. `animate` finds the number of finished lines from the time that has passed.
2. `prepare` starts a new canvas if the view or the size of the window has changed. Then all the lines are new.
3. `add` paints the new lines on the canvas and shows it.
4. The line in progress and the turtle are drawn on top, and never reach the canvas.

`draw` skips the lines outside the view. It makes each of the others from triangles, with round ends and a soft edge
one pixel wide, because SDL itself draws only thin, hard lines.

`camera` uses the same `Frame` without a window. It paints at twice the size in memory and then scales down.

## `turtle::explorer`

Each level multiplies the lines, so drawing enough levels for a deep zoom is impossible. But only a small part of them
is in the window, and the others can be skipped without ever creating them.

| Component | Work |
| --- | --- |
| `Part` | What one symbol grows into at one level: where it leaves the pen, and a circle around its lines |
| `Explorer::grow` | Measures the `Part` of every symbol at every level, each from the level below |
| `Explorer::visible` | Finds the lines for a view |
| `explorerScene` | Chooses the first view and the deepest zoom, with a `Frame` that calls `visible` |
| `explore` | Gives that scene to `run` |

`visible` starts with the axiom at the highest level and decides for each symbol:

```mermaid
flowchart TD
    symbol[Symbol] --> outside{Is its circle outside the view?}
    outside -->|yes| skip[Skip it]
    outside -->|no| small{Is it smaller than 6 pixels, or without a rule?}
    small -->|yes| line[Draw one line from its start to its end]
    small -->|no| rule[Do the same for each symbol of its rule]
    rule --> symbol
```

So the work depends on what the window shows, not on the zoom. There are two limits:

- **Work:** it looks at 50,000 symbols at most. If they are not enough, it starts again with coarser lines.
- **Zoom:** it ends at a billion, where `double` is still exact enough. A line that never gets finer, such as a trunk,
  ends it once it is 1000 windows long.

## `turtle::recorder`

A window and a recording show the same `Scene`. `animate` makes one for a turtle and `explorerScene` one for an
L-system. `run` shows it in a window; the recorder lets `camera` paint it 25 times per second of the animation, and
gives each picture to SDL_image.

| Component | Work |
| --- | --- |
| `record` | Saves the scene of a turtle with a fixed view |
| `fly` | Saves the scene of an L-system, with a view that shrinks towards its start at (0, 0) |

It is a library of its own because of SDL_image: with the CMake option `TURTLE_RECORDER` off, nothing is downloaded.

## Where to add something

| To add | Change |
| --- | --- |
| A drawing | A file in `examples/`, and its name in `CMakeLists.txt` |
| A command for the turtle | `Turtle`, built on `goTo` |
| A symbol | `Pen::apply` in `LSystem.cpp`, and the list in `LSystem.hpp` |
| A key or a mouse action | The event loop in `run` |
| Another kind of picture in the window | A new `Scene` for `run` |

## Build and checks

- `CMakeLists.txt` downloads SDL3 and SDL_image, builds the five libraries, and adds the examples only if this is the
  main project. It turns off the parts of SDL that nothing here uses, such as `SDL_AUDIO`; to use one, take it off that
  list.
- `CMakePresets.json` has two presets: `default`, and `sanitize`, which stops on memory errors and undefined behaviour.
- `.github/workflows/ci.yml` first checks the layout, runs clang-tidy, the sanitizers and Valgrind, and uses the library
  from another project. Then it builds and packages the examples for every system. A tag `v*` also makes a release.
