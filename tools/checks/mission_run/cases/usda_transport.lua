-- USDA: "Neutralize the last Japanese HQ and protect your transports!": the first transport is sunk, the second is afloat: not lost
rawset(_G, "AddDamage", function() end)
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; local p = GetPosition(Mission.HQ); P.put(Mission.IJNAttackGrp[1], p.x, p.z - 9000) end
	if s == 1 and P.is("primary", 2) == "open" and Mission.DMSpawned then P.sink(Mission.IJNAttackGrp) end
	if P.is("primary", 3) == "open" then P.sink(Mission.JapBombers) end
	if s == 1 and P.is("primary", 4) == "open" then P.sink(Mission.JapCV) end
	if s == 1 and P.is("primary", 5) == "open" then s = 2; at = P.t(); P.kill("Troop1") end
	if s == 2 and P.t() > at + 15 then s = 3; P.check(P.ended() == nil, "transport 2 dead " .. tostring(P.unit("Troop2").Dead) .. ", ended " .. tostring(P.ended())); P.stop() end
end
