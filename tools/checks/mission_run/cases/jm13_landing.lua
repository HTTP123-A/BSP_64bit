-- JM13: the first landing ship is near Wake: "Take out the Allied landing ships!" is not done by that
return function() local t = P.t()
	if t == 100 then PreparePhase2() end
	if t == 130 then PreparePhase3() end
	if t == 190 then P.put(Mission.LandShips[1], 100, 100) end
	if t == 200 then P.check(P.is("primary", 3) == "open", "primary 3 " .. tostring(P.is("primary", 3)) .. ", landing ships " .. table.getn(luaRemoveDeadsFromTable(Mission.LandShips))) P.stop() end
end
