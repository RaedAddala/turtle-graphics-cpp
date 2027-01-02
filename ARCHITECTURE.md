# Architecture

A turtle only collects lines. It doesn't know that there is a window, and the window doesn't know where the lines came
from. Everything else follows from this.

```text
include/turtle/    the headers for your programs
  Turtle.hpp         turtle::core
  LSystem.hpp        turtle::lsystem
  Script.hpp         turtle::script
  Player.hpp         turtle::player
  Explorer.hpp       turtle::explorer
src/
  turtle/            moves the turtle and stores its lines
  lsystem/           turns the text of an L-system into moves
  script/            runs Lua code that moves a turtle
  player/            shows the lines in a window, or saves them
  explorer/          finds the lines of an L-system that a view needs
app/               the turtle program, which reads Lua from the terminal
web/               the same for the browser, with a text editor
examples/          drawings as Lua scripts, and the C++ program that records the GIFs of the README
docs/              the pictures of the README
```

## The libraries

```mermaid
flowchart TD
    app[the turtle program] --> script[turtle::script]
    app --> explorer
    app -.-> isocline
    web[the web page] --> script
    web --> explorer
    script --> lsystem
    script -.->|private| Lua
    examples[your C++ program] --> lsystem[turtle::lsystem]
    examples --> player[turtle::player]
    examples --> explorer[turtle::explorer]
    explorer --> lsystem
    explorer --> player
    lsystem --> core[turtle::core]
    player --> core
    player -.->|private| SDL3
    player -.->|private| msf_gif
```

An arrow means "uses". `turtle::lsystem` and `turtle::player` don't know each other: they meet only in the `Turtle` of
`turtle::core`, and in `turtle::explorer`, which needs both. SDL3 and msf_gif, which writes GIF files, are private to
the player, so no public header includes them.

This is what happens in the program from the [README](README.md#the-library):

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

All the lines exist before the window opens. `play` only decides how many of them to show at a given time. Two programs
are different: `explore` works out its lines while the window is open, and [`turtle`](#the-turtle-program) adds more.

Positions and lengths are in steps, with (0, 0) in the center and y pointing up. Only `turtle::player` and
`turtle::explorer` know pixels.

## `turtle::core`

A `Point` is a `std::complex<double>`: adding moves it and multiplying turns it. A `Line` keeps the width, color and
heading it was drawn with. Moves with the pen up are kept too, with `penDown = false`.

Every command that moves ends in `goTo`, which adds the line: `forward` calls it directly and `circle` through many
short `forward`s. Only `dot` adds its line itself, because it has no length.

## `turtle::lsystem`

A `Pen` holds what the symbols change: position, heading, length, width and color. `Pen::apply` does the action of a
symbol, here and in `turtle::explorer`.

`draw` works in two parts:

1. It replaces every symbol that has a rule by its text, once per level.
2. It reads the final text and applies each symbol to a `Pen`. `[` puts the pen on a stack and `]` takes it back.

## `turtle::script`

Each command is a small C++ function in the table `commands`, which calls the `Turtle`. Code can't hang or fill the
memory with lines: it stops after 100 million steps of Lua, or a million lines. Lua is compiled as C++, so that an error
in a script is an exception and cleans up like one.

`explore{...}` needs the player, which this library doesn't know. So it only reads the L-system, and calls a function that
the program gives to `script`.

## `turtle::player`

| File | Work |
| --- | --- |
| `Player.cpp` | `show` and `play`; `animate` makes the `Scene` of a turtle, and `change` shows another one in the open window |
| `Window.cpp` | `run` opens the window for a `Scene` and handles the mouse and the keys |
| `Painter.cpp` | `Painter` turns lines into triangles for SDL, and `fit` finds the first view |
| `Save.cpp` | `save` and `record`; `camera` paints a `Scene` in memory |

A `Scene` has the first view, the deepest zoom and a `Frame`, a function that paints one view at one moment and returns
whether the picture still changes.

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
    record --> animate
    record --> saveGif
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

`camera` uses the same `Frame` without a window. It paints at twice the size in memory and then scales down. For an
animation, `saveGif` lets it paint 25 pictures per second.

## `turtle::explorer`

Each level multiplies the lines, so drawing enough levels for a deep zoom is impossible. But only a small part of them
is in the window, and the others can be skipped without ever creating them.

`grow` measures what every symbol becomes at every level: where it leaves the pen, and a circle around its lines.
`visible` finds the lines for a view. `explore` shows them with `run`, and `fly` saves them with `saveGif`, with a view
that shrinks towards the start at (0, 0).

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

## The turtle program

`app/Main.cpp` has two threads, because both the window and the terminal wait for the user:

```mermaid
sequenceDiagram
    participant terminal as terminal thread
    participant window as first thread
    terminal->>terminal: reads a line with isocline
    terminal->>terminal: run(lua, code) moves its own turtle
    terminal->>window: onFirstThread: copy the turtle, new Scene
    window->>window: run starts again and animates the new lines
```

The threads share no turtle: the window only ever shows its copy, and the terminal waits while it is made. `undo` takes
the turtle from a list of copies, one from before each change, up to 5 million lines in total.

`explore{...}` gives the whole fractal to the turtle, so that `undo` and `save` need to know nothing about it. Its `Scene`
then takes the place of the animation in `change`.

`app/isocline.c` includes the code of isocline, with a few changes for pasted text and very narrow terminals.

## The web page

`web/Main.cpp` runs the same window in the browser, without threads: the button of `web/index.html` calls `drawCode`
while `run` waits for an event. A page can't really wait, so Emscripten's Asyncify pauses `run` and gives the browser
its turn. Therefore the player needs no changes for the web.

The text editor is [CodeMirror](https://codemirror.net/), loaded from a CDN. Without a connection to it, the page uses a
plain text field. The list of commands is the table in `LANGUAGE.md`. SDL has no event for two fingers in the browser, so
the page turns them into the wheel.

## Where to add something

| To add | Change |
| --- | --- |
| A drawing | A `.lua` file in `examples/`, a picture with the same name in `docs/`, and the name in `web/index.html` |
| A command for the turtle | `Turtle`, built on `goTo`, the table in `Script.cpp` and the one in `LANGUAGE.md` |
| A command for the program | The table in `app/Main.cpp` |
| A symbol | `Pen::apply` in `LSystem.cpp`, and the list in `LSystem.hpp` |
| A key or a mouse action | The event loop in `run`, or `look` |
| Another kind of picture in the window | A new `Scene` for `run` |

## Build and checks

- `CMakeLists.txt` downloads SDL3, Lua and msf_gif and builds the five libraries. Only if this is the main project, it
  adds the program, with isocline, and `record`, or the web page if Emscripten builds it. It turns off the parts of
  SDL that nothing here uses, such as `SDL_AUDIO`; to use one, take it off that list.
- `CMakePresets.json` has two presets: `default`, and `sanitize`, which stops on memory errors and undefined behaviour.
- `.github/workflows/ci.yml` first checks the layout, runs clang-tidy, the sanitizers and Valgrind, and uses the library
  from another project. Then it builds and packages the programs for every system, and publishes the web page on GitHub
  Pages. A tag `v*` also makes a release.
