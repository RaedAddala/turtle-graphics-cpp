bgcolor(12, 18, 38)
width(2)

-- Each snowflake fits exactly between the notches of the next.
local radius = 21.5
for i = 0, 5 do
  penup() home() left(30*i) forward(radius) right(150) pendown()
  color(255 - 39*i, 255 - 27*i, 255 - 7*i)
  local side, level = radius * math.sqrt(3), 3 + i//2
  lsystem{axiom = "F--F--F", rules = {F = "F+F--F+F"}, angle = 60, length = side / 3^level, level = level}
  radius = side
end
