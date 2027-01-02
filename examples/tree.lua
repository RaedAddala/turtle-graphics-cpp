bgcolor(12, 18, 38)
penup() setpos(0, -330) pendown()
left(90)
width(26)
color(125, 80, 50)

lsystem{
  axiom = "X",
  rules = {X = "F[+@!'X][-@!'X]"},
  angle = 28, shorter = 0.76, thinner = 0.68, length = 165, level = 12,
  colors = {{140, 95, 55}, {150, 130, 65}, {130, 175, 75}, {155, 225, 110}},
}
