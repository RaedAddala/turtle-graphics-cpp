bgcolor(12, 18, 38)
penup() setpos(-384, -330) pendown()
width(1.6)

lsystem{axiom = "YF", rules = {X = "YF+XF+Y", Y = "XF-YF-X"}, angle = 60, length = 3, level = 8}
fade{{100, 240, 190}, {80, 150, 255}, {210, 100, 250}}
