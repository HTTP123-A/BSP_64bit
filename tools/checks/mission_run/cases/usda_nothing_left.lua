-- USDA: the cruisers have come, then all own ships are sunk and the base falls: lost, not endless
rawset(_G, "AddDamage", function() end)
local s = 0
P.last(function() P.check(P.ends() == "lost", "nothing left, ends " .. P.ends()) end)
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; local p = GetPosition(Mission.HQ); P.put(Mission.IJNAttackGrp[1], p.x, p.z - 9000) end
	if s == 1 and Mission.DMSpawned and P.is("primary", 2) == "open" then s = 2; at = P.t(); P.capture(Mission.HQ, 2) end
	if s == 2 then for _, u in ipairs(P.alive(0)) do local k = luaGetType(u); if k == "ship" or k == "plane" then P.kill(u) end end end
	if s == 2 and P.t() > at + 60 then s = 3; P.stop() end
end
