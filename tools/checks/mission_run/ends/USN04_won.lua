-- USN04: won by the bombers shot down, the Shoho and the Japanese carriers sunk
-- USN04: walk
ForceSelectUnit = function() end
return function()
	local t = P.t()
	if t > 60 and math.mod(t, 5) == 0 and Mission.MissionPhase then
		if t == 100 then SetSelectedUnit(Mission.Lex) end
		if P.is("primary",1)=="open" and Mission.BomberWave>=2 then P.sink(Mission.IJNBombersLex) P.sink(Mission.IJNFightersLex)
		elseif Mission.MissionPhase==2 and P.is("primary",2)=="open" then P.kill(Mission.Shoho)
		elseif Mission.MissionPhase==3 and P.is("primary",3)=="open" then P.sink(Mission.IJNCVs)
		elseif Mission.MissionPhase==99 and not Mission.LexExploded then Mission.LexHits = 15
		elseif P.is("primary",5)=="open" then P.kill(Mission.Lex) end
	end
end
