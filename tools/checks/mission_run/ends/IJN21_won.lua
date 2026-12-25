-- IJN21: won by the submarines and the attackers sunk and both battleships brought out of the area
P.last(function() P.check(P.ends() == "won", "ended " .. P.ends()) end)
return function()
	if Mission.MissionPhase == 1 and math.mod(P.t(), 60) == 0 then P.sink(Mission.TotalSubs) end
	if Mission.MissionPhase == 2 and Mission.USNPhaseTwo and P.is("primary", 2) == "open" and math.mod(P.t(), 60) == 0 then P.sink(Mission.USNPhaseTwo) end
	if Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then P.put(Mission.Yamato, -5100, 5000); P.put(Mission.Musashi, -5100, 4000) end
end
