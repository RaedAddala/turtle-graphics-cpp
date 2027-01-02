bgcolor(12, 18, 38)
left(90)

local radius, joints = 335, 6

local function arm(length)
  local x, y = pos()
  for i = 1, joints do
    local done, share = i / joints, math.sqrt(length / radius)
    width(1 + length/50 * (1 - done))
    color(70 + 175*share, 130 + 120*share, 230 + 25*share)
    forward(length / joints)

    local side = length * math.min(0.7*done, 0.6*(1 - done))
    if side >= 3 then
      left(60) arm(side) right(120) arm(side) left(60)
    end
  end
  penup() setpos(x, y) pendown()
end

for i = 1, 6 do arm(radius) right(60) end
