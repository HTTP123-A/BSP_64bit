-- PRCP05: the airfield is shelled from afar before the first objective is done: the mission goes on
return function()
	local t = P.t()
	if t == 6 then AddDamage(Mission.Airfield, 1000000) end
	if t == 20 then local m = GetPosition(Mission.Hangar); P.put(Mission.Atlanta, m.x + 1500, m.z) end
	if t == 80 then P.check(P.is("primary", 4) == "open", "primary 1 " .. P.is("primary", 1) .. ", primary 4 " .. P.is("primary", 4)) end
	if t == 85 then AddDamage(Mission.Airfield, 1000000) end
	if t == 95 then P.check(Mission.Airfield.Dead, "then the airfield can be destroyed"); P.stop() end
end
