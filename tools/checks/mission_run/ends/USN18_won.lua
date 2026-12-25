-- USN18: won by the landing on Iwo Jima, phase by phase
USN18_MODE = "win"
-- a normal win: the B-29s arrive, the Ohkas and two waves of flying boats are shot down, the guns destroyed, the headquarters taken
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	local p = Mission.MissionPhase
	if P.is("primary", 1) == "open" and t > 130 then local g = GetPosition(Mission.BmbNav); P.put(Mission.Bombas[1], g.x, g.z); SetPosition = nil
		if t > 150 and P.is("primary", 1) == "open" then luaGetDistance3D = function() return 500 end end end
	if p == 2 then
		if P.is("primary", 2) == "open" then P.sink(Mission.OkhaGang) elseif P.is("primary", 3) == "open" then P.sink(Mission.FlyingBoats) end
	elseif P.is("primary", 4) == "open" then P.sink(Mission.Guns)
	elseif p == 4 then if not Mission.p4 then Mission.p4 = t end if t == Mission.p4 + 30 then P.capture(Mission.JapHQ, 0) end end
end
