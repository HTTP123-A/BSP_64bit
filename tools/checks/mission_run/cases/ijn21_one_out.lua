-- IJN21: phase 3 "Escort Yamato and Musashi out of the area!": only the Yamato gets out
local s = 0
return function()
	if s == 0 and Mission.MissionPhase == 1 and P.t() % 60 == 0 then P.sink(Mission.TotalSubs) end
	if s == 0 and Mission.MissionPhase == 2 and Mission.USNPhaseTwo and P.is("primary", 2) == "open" and P.t() % 60 == 0 then P.sink(Mission.USNPhaseTwo) end
	if s == 0 and Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then s = 1; at = P.t(); P.put(Mission.Yamato, -4000, 5000); P.put(Mission.Musashi, 4000, -5000) end
	if s == 1 and P.t() == at + 20 then P.put(Mission.Yamato, -5100, 5000); P.put(Mission.Musashi, 4000, -5000) end
	if s == 1 and (P.ended() or P.t() == at + 300) then s = 2; P.check(not P.ended(), "ended " .. tostring(P.ended()) .. " with the Musashi at x " .. math.floor(GetPosition(Mission.Musashi).x)); P.stop() end
end
