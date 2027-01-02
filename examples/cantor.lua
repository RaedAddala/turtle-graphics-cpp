bgcolor(12, 18, 38)

for level = 0, 5 do
  local length = 1200 / 3^level
  penup() setpos(-600, 250 - 100*level) pendown()
  width(math.min(30, length / 2))
  color(255 - 3*level, 210 - 26*level, 100 + 8*level)
  lsystem{axiom = "F", rules = {F = "FGF", G = "GGG"}, length = length, level = level}
end
