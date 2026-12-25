-- IJN29: phase 1: the Hakuryu is lost before the second bomber wave
local s = 0
return function()
	if s == 0 and Mission.AttackWaves == 1 and Mission.InitPlanes and table.getn(Mission.InitPlanes) > 0 then s = 1; at = P.t(); P.kill("Hakuryu") end
	if s == 1 and P.t() == at + 60 then P.sink(Mission.InitPlanes); P.kill(Mission.Tilman) end
	if s == 1 and P.t() > at + 60 and P.t() < at + 590 and P.t() % 60 == 0 then P.sink(Mission.InitPlanes) end
	if s == 1 and P.t() == at + 600 then P.check(Mission.MissionPhase > 1, "phase " .. Mission.MissionPhase .. ", bomber waves " .. Mission.AttackWaves .. ", carriers " .. table.getn(luaRemoveDeadsFromTable(Mission.JapCV)) .. ", ended " .. tostring(P.ended())) end
end
