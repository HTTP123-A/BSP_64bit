-- USDA: phase 2 against the carriers: the last Japanese airfield sends its planes too
rawset(_G, "AddDamage", function() end)
local s, n = 0, 0
local old = luaAirfieldManager; luaAirfieldManager = function(u, ...) if u == Mission.JapAF then n = n + 1 end return old(u, unpack(arg)) end
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; local p = GetPosition(Mission.HQ); P.put(Mission.IJNAttackGrp[1], p.x, p.z - 9000) end
	if s == 1 and P.is("primary", 2) == "open" and Mission.DMSpawned then P.sink(Mission.IJNAttackGrp) end
	if P.is("primary", 3) == "open" then P.sink(Mission.JapBombers) end
	if s == 1 and P.is("primary", 4) == "open" then s = 2; at = P.t() end
	if s == 2 and P.t() > at + 20 then s = 3; P.check(n > 0, "airfield side " .. Mission.JapAF.Party .. ", its orders to launch: " .. n); P.stop() end
end
