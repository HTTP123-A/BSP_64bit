-- LOMP06: the player's torpedoes sink both crucial cargo ships, one of them was never looked at in the periscope
return function()
	local t = P.t()
	if P.is("primary", 1) == "open" and not Mission.at then Mission.at = t; Scoring_SetRanking = function(m) Mission.gotMedal = m end; Mission.CrucialCargo1.reconned = true; P.kill(Mission.CrucialCargo2) end
	if Mission.at and t == Mission.at + 5 then P.kill(Mission.CrucialCargo1) end
	if Mission.at and t == Mission.at + 5 then P.last(function() P.check(P.ends() == "won" and P.is("primary", 1) == "completed" and P.is("primary", 2) == "completed", "ended " .. P.ends() .. ", primary 1 " .. P.is("primary", 1) .. ", primary 2 " .. P.is("primary", 2)) end) end
end
