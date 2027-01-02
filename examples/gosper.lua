bgcolor(12, 18, 38)
penup() setpos(98, -326) pendown()
width(5.5)

lsystem{
  axiom = "FX",
  rules = {X = "X+YF++YF-FX--FXFX-YF+", Y = "-FX+YFYF++YF+FX--FX-Y"},
  angle = 60, length = 12.15, level = 4,
}
fade{{255, 225, 120}, {250, 110, 80}, {190, 50, 140}, {90, 60, 200}}
