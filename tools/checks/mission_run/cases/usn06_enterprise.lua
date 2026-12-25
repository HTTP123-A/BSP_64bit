-- USN06: the Enterprise is sunk in the first phase: the second phase still begins, and the third
local sunk, ph2, ph3
P.last(function() P.check(P.ends() == "won", "phase " .. tostring(Mission.MissionPhase) .. ", primary 2 " .. tostring(P.is("primary", 2)) .. ", primary 3 " .. tostring(P.is("primary", 3)) .. ", end: " .. P.ends()) end)
return function()
	local t = P.t()
	if not sunk and P.is("primary", 1) == "open" then sunk = t; P.kill("Enterprise") end
	if sunk and t == sunk + 20 then P.sink(Mission.IntroTrgs) end
	if not ph2 and P.is("primary", 2) == "open" then ph2 = t; local g = GetPosition(Mission.TroopGoTo); for _, u in pairs(Mission.USTransports) do P.put(u, g.x, g.z) end end
	if not ph3 and P.is("primary", 3) == "open" then ph3 = t; P.sink(Mission.Marus) end
	if sunk and t == sunk + 400 then P.stop() end
end
