# The language

The `turtle` program draws what you type. You write [Lua](https://www.lua.org/manual/5.5/), a small programming
language, with the commands of Python's turtle.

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
| `home()` | | Moves to (0, 0) and faces right |
| `circle(50)` | | Draws a circle with this radius to the left of the turtle, or to the right if it is negative |
| `circle(50, 180)` | | Draws only part of the circle, in degrees |
| `dot(10)` | | Draws a dot with this diameter |
| `penup()` | `pu` | Moves without drawing from now on |
| `pendown()` | `pd` | Draws again |
| `width(3)` | | Sets the width of the next lines |
| `color(255, 120, 0)` | | Sets the color of the next lines: red, green and blue, from 0 to 255 |
| `bgcolor(12, 18, 38)` | | Sets the color behind the drawing |
| `hideturtle()` | `ht` | Hides the turtle |
| `showturtle()` | `st` | Shows it again |
| `clear()` | | Erases the lines; the turtle stays where it is |

You can write several commands on one line. Capital letters matter, and everything after `--` is a comment.
`print` and the functions in `math`, such as `math.sin`, are there too. `math.random` gives the same numbers in every
drawing, unless you call `math.randomseed` with another number than 1.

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

## The program

| Command | |
| --- | --- |
| `undo()` | Takes back your last input |
| `save("tree.png")` | Saves the drawing as a picture, `.png` or `.svg` |
| `save("tree.lua")` | Saves what you typed |
| `dofile("tree.lua")` | Runs a saved file; `turtle tree.lua` does the same when you start the program |
| `help()` | Lists the commands |

An input without its `end` or closing bracket continues on the next line. Ctrl+D closes the program, like closing the
window.

| Key | |
| --- | --- |
| Up, Down | Earlier inputs |
| Tab | Completes a command |
| Ctrl+R | Searches the earlier inputs |
| Ctrl+C | Clears the line |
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
| `the drawing has too many lines` | More than a million; `undo()` or `clear()` helps |
