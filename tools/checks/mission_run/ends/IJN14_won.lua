-- IJN14: won by bombers reach the release point, installations, final guns and capital ships destroyed
return function()
	local M = Mission
	if P.t() == 60 then P.put("Liz1", 1000, 6500) end
	if M.MissionPhase == 2 and P.is("primary", 3) == "open" then P.sink(M.LandInstall) end
	if M.MissionPhase == 3 and P.is("primary", 4) == "open" then P.sink(M.FinalGuns) end
	if P.is("primary", 5) == "open" then P.sink(M.CapitalShips) end
end
