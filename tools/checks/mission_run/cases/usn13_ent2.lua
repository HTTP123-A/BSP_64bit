-- USN13: the Enterprise is the one carrier lost, in the second phase; then a normal win
local M = "ent2"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if Mission.MissionPhase == 1 and Mission.Ph1CheckTime then
		if M == "ent1" then P.kill("Enterprise") end
		P.sink(Mission.AttackWave)
	elseif Mission.MissionPhase == 2 and (P.is("primary", 2) == "open" or M ~= "win") then
		if M == "ent2" then P.kill("Enterprise") end
		if M == "maru" then P.kill("Maru10") end
		if P.is("primary", 2) == "open" then P.sink(Mission.JapFighta) end
	elseif Mission.MissionPhase == 3 and Mission.IowaGrp then P.sink(Mission.TotalTrgs) end
end
