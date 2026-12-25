-- USDA: "Protect the base and the Alaska until reinforcements arrive!": the Japanese take the base: lost
rawset(_G, "AddDamage", function() end)
local s = 0
P.last(function() P.check(P.ends() == "lost", "base taken, cruisers here " .. tostring(Mission.DMSpawned) .. ", ends " .. P.ends()) end)
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; at = P.t(); P.capture(Mission.HQ, 1) end
	if s == 1 and P.t() > at + 20 then s = 2; P.stop() end
end
