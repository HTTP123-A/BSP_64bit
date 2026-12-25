-- EVERY USN06: the Chicago is sunk in the first phase: the second one still begins, with another ship marked
local sunk
P.last(function() P.check(P.is("primary", 2) == "open" and Mission.PlaneTime and GetSelectedUnit() ~= nil, "phase " .. tostring(Mission.MissionPhase) .. ", primary 2 " .. tostring(P.is("primary", 2))) end)
return function()
	local t = P.t()
	if not sunk and P.is("primary", 1) == "open" then sunk = t; P.kill("Chicago") end
	if sunk and t == sunk + 20 then P.sink(Mission.IntroTrgs) end
	if sunk and t == sunk + 120 then P.stop() end
end
