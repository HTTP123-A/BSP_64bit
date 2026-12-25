-- USNC2: won by the convoy, the submarine and the Fuso, phase by phase
local which = "Haru5"
return function()
	local t = P.t()
	if t == 40 then  end
	if t == 60 then P.put("Midway", 0, -7000) end
	if t == 90 then for _, u in pairs(Mission.JapCV) do P.kill(u) end end
	if t == 120 then P.sink(Mission.SurfaceShips or {}) end
	if t == 200 then P.stop() end
end
