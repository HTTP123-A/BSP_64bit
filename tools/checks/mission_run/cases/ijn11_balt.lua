-- IJN11: Baltimore sunk in phase 1, then the headquarters goes neutral
local a, b
return function()
	if P.t() >= 60 and Mission.MissionPhase == 1 and not a then a = P.t(); P.kill("Baltimore") end
	if a and P.t() >= a + 60 and not b then b = true; Mission.HQ.Party = 2 end
	if P.t() == 400 then P.check(P.is("primary", 2) == "open", "phase " .. Mission.MissionPhase .. ", primary 1 " .. P.is("primary", 1) .. ", primary 2 " .. P.is("primary", 2)) end
end
