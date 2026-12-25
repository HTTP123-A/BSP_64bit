-- PRCP03: the Suwannee is lost: the Sangamon gets her two squadrons
return function()
	local t = P.t()
	if P.is("primary", 2) == "open" and not Mission.at then Mission.at = t; local old = SetAirBaseSlotCount; SetAirBaseSlotCount = function(u, n) if u == Mission.CV26 then Mission.slots = n end return old(u, n) end end
	if Mission.at and t == Mission.at + 5 then Mission.slots = nil; P.sink({ Mission.CV27 }) end
	if Mission.at and t == Mission.at + 12 then P.check(Mission.slots == 4, "squadrons of the Sangamon set to " .. tostring(Mission.slots)); P.stop() end
end
