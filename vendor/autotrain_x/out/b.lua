function Tick(n) local a = 0; for i = 1, n do local v = { x = i, y = i * 0.5 }; a = a + v.x * v.y - math.floor(a * 0.001) end return a end
local t=os.clock(); Tick(3000000); print("vm64", os.clock()-t)
