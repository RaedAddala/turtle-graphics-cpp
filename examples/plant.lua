bgcolor(12, 18, 38)
penup() setpos(-290, -330) pendown()
left(65)
width(7)
color(130, 85, 50)

lsystem{
  axiom = "X",
  rules = {X = "F+[['!X]-'!X]-F[-F'!X]+'!X", F = "FF"},
  angle = 25, thinner = 0.72, length = 2.4, level = 7,
  colors = {{120, 110, 55}, {115, 145, 65}, {120, 185, 85}, {150, 235, 110}},
}
