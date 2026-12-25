-- IJN12: the Essex is sunk before anybody has identified her: phase 1 still ends
return function()
	if P.t() == 60 then P.kill("Essex") end
	if P.t() == 100 then P.check(P.is("primary", 4) == "completed" and Mission.MissionPhase ~= 1, "Essex sunk, primary 4 " .. P.is("primary", 4) .. ", phase " .. Mission.MissionPhase); P.stop() end
end
