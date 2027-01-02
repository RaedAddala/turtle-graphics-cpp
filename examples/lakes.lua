bgcolor(12, 18, 38)
penup() setpos(-189, -189) pendown()
width(3.5)

lsystem{
  axiom = "F+F+F+F",
  rules = {F = "F+G-FF+F+FF+FG+FF-G+FF-F-FF-FG-FFF", G = "GGGGGG"},
  angle = 90, length = 10.5, level = 2,
}
fade{{100, 240, 190}, {80, 150, 255}, {210, 100, 250}}
