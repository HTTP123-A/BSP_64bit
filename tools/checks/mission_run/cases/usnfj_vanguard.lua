-- USNFJ: the vanguard is sunk: the objective is done when the bases become the target
return function()
	local t = P.t()
	if P.is("primary", 1) == "open" and not Mission.at then Mission.at = t; local m = GetPosition(Mission.Maine); P.put(Mission.LST, m.x + 50, m.z) end
	if P.is("primary", 2) == "open" then P.sink(Mission.Vangaurd) end
	if P.is("primary", 3) == "open" then P.check(P.is("primary", 2) == "completed", "primary 2 " .. P.is("primary", 2)); P.stop() end
end
