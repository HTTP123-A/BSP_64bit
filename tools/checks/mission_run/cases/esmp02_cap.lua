-- ESMP02: the first fighters are shot down when the film of the raid ends: the objectives still have to come
return function() local t = P.t()
	if t == 60 then P.sink(Mission.LaunchedCAP); Mission.LaunchedCAP = {}; Mission.MidwayWave = Mission.MidwayWave or {}; luaDelay(luaAirfieldAttackMovieEnd, 1) end
	if t == 65 then P.check(P.is("primary", 3) == "open", "primary 3 " .. tostring(P.is("primary", 3))) P.stop() end
end
