# The language

The `turtle` program and its [web page](https://raedaddala.github.io/turtle-graphics-cpp/) draw what you type.
You write [Lua](https://www.lua.org/manual/5.5/), a small programming language, with the commands of Python's turtle.

```lua
for i = 1, 4 do forward(100) right(90) end
```

This draws a square: four times, the turtle goes 100 steps forward and turns right by 90 degrees.

The turtle starts in the center, at (0, 0), and faces right. The window shows 1280 × 720 steps, and zooms out when the
drawing gets larger.

## Commands

| Command | Short | |
| --- | --- | --- |
| `forward(100)` | `fd` | Moves forward |
| `back(100)` | `bk` | Moves backward without turning |
| `left(90)` | `lt` | Turns left, in degrees |
| `right(90)` | `rt` | Turns right, in degrees |
| `setpos(50, -20)` | | Moves to a point without turning; x grows to the right and y upwards |
| `setheading(90)` | `seth` | Faces a direction: 0 is right, 90 is up |
| `pos()` | | Gives the position, as in `local x, y = pos()` |
| `heading()` | | Gives the direction it faces, in degrees |
| `home()` | | Moves to (0, 0) and faces right |
| `circle(50)` | | Draws a circle with this radius to the left of the turtle, or to the right if it is negative |
| `circle(50, 180)` | | Draws only part of the circle, in degrees |
| `dot(10)` | | Draws a dot with this diameter |
| `penup()` | `pu` | Moves without drawing from now on |
| `pendown()` | `pd` | Draws again |
| `width(3)` | | Sets the width of the next lines |
| `color("red")` | | Sets the color of the next lines. The [names](#colors) are those of common colors |
| `color(255, 120, 0)` | | The same with red, green and blue, from 0 to 255 |
| `bgcolor(12, 18, 38)` | | Sets the color behind the drawing |
| `hideturtle()` | `ht` | Hides the turtle |
| `showturtle()` | `st` | Shows it again |
| `clear()` | | Erases the lines; the turtle stays where it is |
| `fade{"red", "blue"}` | | Colors all lines so far, from the first color at the start to the last at the end |
| `lsystem{...}` | | Draws an [L-system](#l-systems) |
| `explore{...}` | | Replaces the drawing by a whole L-system, with new details while you zoom in |

You can write several commands on one line. Capital letters matter, and everything after `--` is a comment.
`print` and the functions in `math`, such as `math.sin`, are there too. `math.random` gives the same numbers in every
drawing, unless you call `math.randomseed` with another number than 1.

### Colors

`black`, `white`, `gray`, `red`, `orange`, `yellow`, `green`, `blue`, `purple`, `pink` and `brown`. Every other color
needs three numbers. In a list, they have their own brackets: `fade{"red", {0, 0, 255}}`.

## Examples

```lua
for i = 1, 5 do fd(200) rt(144) end  -- a star
```

```lua
for i = 1, 100 do fd(3*i) rt(89) end  -- a spiral
```

A function is a command of your own:

```lua
function polygon(sides, size)
  for i = 1, sides do fd(size) rt(360/sides) end
end

for i = 3, 8 do polygon(i, 80) end
```

A function can also use itself, and that draws fractals:

```lua
function tree(size)
  if size < 4 then return end
  fd(size)
  lt(30) tree(size*0.7)
  rt(60) tree(size*0.7)
  lt(30) bk(size)
end

lt(90) tree(150)
```

```lua
function koch(size, level)
  if level == 0 then fd(size) return end
  for _, angle in ipairs{60, -120, 60, 0} do
    koch(size/3, level - 1)
    lt(angle)
  end
end

for i = 1, 3 do koch(400, 5) rt(120) end
```

## L-systems

An L-system describes a fractal as text: at every level, its rules replace symbols with more text. This is the dragon
curve:

```lua
lsystem{axiom = "FX", rules = {X = "X+YF+", Y = "-FX-Y"}, angle = 90, length = 7, level = 12}
```

| Setting | Without it | |
| --- | --- | --- |
| `axiom` | nothing | The text at the start |
| `rules` | none | What replaces a symbol at every level |
| `angle` | 0 | How far `+` and `-` turn, in degrees |
| `length` | 10 | The length of a line |
| `level` | 5 | How often the rules are used; every level multiplies the lines |
| `shorter`, `thinner` | 0.7 | What `@` does to the length, and `!` to the width |
| `colors` | none | The colors that `'` goes through, such as `{"brown", {150, 235, 110}}` |

`explore` takes the same settings, except for `length` and `level`. It always fits the window and adds details while you
zoom in, up to a billion times. Put it at the end of a script, because it takes over the window until the next input.

The [README](https://github.com/RaedAddala/turtle-graphics-cpp/blob/master/README.md#l-systems) explains the symbols,
and the scripts in [examples](examples) show more of them.

## The program

These commands and keys are only in the program. The web page has buttons instead and starts a new drawing every time.

| Command | |
| --- | --- |
| `undo()` | Takes back the last input that changed the drawing. Your functions stay |
| `save("tree.png")` | Saves the drawing: `.png` and `.svg` are pictures |
| `save("tree.gif", 5)` | Saves an animation that takes this many seconds |
| `save("tree.lua")` | Saves what you typed, except for inputs with `save`, with errors or taken back |
| `dofile("tree.lua")` | Runs a file; `turtle tree.lua` does the same when you start the program |
| `help()` | Lists the commands |

Put `undo()` and `save` on a line of their own: the rest of that line is drawn, but never in a saved script. Define your
functions in an input of their own too, because a saved script has nothing of an input that you took back. A script that
the drawing runs can't be overwritten, so save under another name.

An input without its `end` or closing bracket continues on the next line. Two empty lines give it up. Ctrl+D closes the
program, like closing the window. In the window, the mouse and the keys work as in the
[README](https://github.com/RaedAddala/turtle-graphics-cpp/blob/master/README.md#use).

| Key | |
| --- | --- |
| Up, Down | Earlier inputs |
| Tab | Completes a command |
| Ctrl+R | Searches the earlier inputs |
| Ctrl+C | Clears the line; during a calculation, it closes the program |
| F1 | Shows all keys |

## When something is wrong

The program shows a message with the line, and keeps what it drew until then. `undo()` takes that back too.

| Message | Reason |
| --- | --- |
| `attempt to call a nil value (global 'jump')` | There is no command `jump` |
| `bad argument #1 to 'fd' (number expected, got no value)` | The number is missing |
| `bad argument #1 to 'fd' (the number is too large)` | For example after dividing by 0 |
| `stack overflow` | A function that uses itself has no `if` that stops it |
| `this takes too long` | The code may never end |
| `the drawing has too many lines` | More than a million, or an L-system with a high `level`; `undo()` or `clear()` helps |
