-- USN04: the Shoho's planes sink the Lexington, the only base of the player: the mission is lost, it does not stand still
ForceSelectUnit = function() end
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	local t = P.t()
	if t > 60 and math.mod(t, 5) == 0 and Mission.MissionPhase then
		if t == 100 then SetSelectedUnit(Mission.Lex) end
		if P.is("primary", 1) == "open" and Mission.BomberWave >= 2 then P.sink(Mission.IJNBombersLex); P.sink(Mission.IJNFightersLex)
		elseif Mission.MissionPhase == 2 and P.is("primary", 2) == "open" then P.kill(Mission.Lex) end
	end
end
