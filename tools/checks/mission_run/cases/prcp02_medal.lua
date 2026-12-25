-- PRCP02: every objective is done, the medal has to be gold and not bronze
return function()
	local t = P.t()
	if t == 60 then Scoring_SetRanking = function(m) Mission.gotMedal = m end; luaDelay = function() end end		-- the phases by hand
	if t == 61 then for i = 1, 4 do luaObj_Add("primary", i); luaObj_Completed("primary", i) end luaObj_Add("secondary", 1); luaObj_Completed("secondary", 1); PreparePhase5(); luaIngameMovieEnd9() end
	if t == 62 then P.sink(Mission.SecTargets); CheckSecObjective2(); P.damage("Hiyo", 0.15); Victory() end
	if t == 63 then P.check(P.ends() == "won" and Mission.gotMedal == MEDAL_GOLD, "ended " .. P.ends() .. ", medal " .. tostring(Mission.gotMedal)); P.stop() end
end
