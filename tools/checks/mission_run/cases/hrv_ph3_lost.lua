-- HRV: phase 3: the whole fleet, the boats, the submarine and the airfield are gone: lost, not endless
local s = 0
P.last(function() P.check(P.ends() == "lost", "phase " .. tostring(Mission.MissionPhase) .. ", nothing left, ends " .. tostring(P.ends())) end)
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; P.sink(Mission.FletcherWave) end
	if s == 1 and P.is("primary", 2) == "open" then s = 2; P.capture(Mission.JapAF, 1); for _, u in pairs(Mission.CBGang) do P.capture(u, 1) end end
	if s == 2 and Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then s = 3; at = P.t(); P.sink(P.alive(1)) end
	if s == 3 and P.t() > at + 5 then P.sink(P.alive(1)) end
	if s == 3 and P.t() > at + 60 then s = 4; P.stop() end
end
