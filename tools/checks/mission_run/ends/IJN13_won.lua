-- IJN13: won by convoy sunk, Zuikaku lost to the planes, both American groups sunk
return function()
	local M = Mission
	if M.MissionPhase == 1 and P.t() > 60 then P.sink(M.ConvoyGang) end
	if M.MissionPhase == 2 and P.is("primary", 2) == "open" and M.SecWave then P.kill("Zuikaku") end
	if M.MissionPhase == 3 and P.is("primary", 3) == "open" then P.sink(M.USGrp) end
end
