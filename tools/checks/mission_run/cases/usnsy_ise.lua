-- USNSY: the Ise, the Tone and the Chikuma are sunk after the King George V has reached the harbor: the objective to sink them is done
local s = 0
return function()
	if P.is("primary", 1) == "open" then P.sink(Mission.JapRaid) end
	if s == 0 and P.is("primary", 2) == "open" and P.is("secondary", 1) == "open" then s = 1; local p = GetPosition(Mission.HarborEntrance); P.put(Mission.KGV, p.x + 500, p.z) end
	if s == 1 and P.is("primary", 3) == "open" then s = 2; at = P.t(); P.sink(Mission.SurfaceShips) end
	if s == 2 and P.t() > at + 10 then s = 3; P.check(P.is("secondary", 1) == "completed", "all three sunk in phase " .. Mission.MissionPhase .. ", secondary1 " .. P.is("secondary", 1)); P.stop() end
end
