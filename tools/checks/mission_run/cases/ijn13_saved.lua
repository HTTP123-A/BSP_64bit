-- IJN13: the convoy is sunk, then every attacking plane is shot down until t=600 and Zuikaku lives: does anything come after that?
return function()
	local M = Mission
	if P.t() > 60 and M.MissionPhase == 1 then P.sink(M.ConvoyGang) end
	if M.MissionPhase == 2 and P.t() > 100 and P.t() < 600 then if M.AttackWave then P.sink(M.AttackWave) end if M.SecWave then P.sink(M.SecWave) end end
	if P.t() == 700 then P.check(M.MissionPhase == 3 or table.getn(luaRemoveDeadsFromTable(M.SecWave or {})) > 0, "phase " .. M.MissionPhase .. ", primary 2 " .. P.is("primary", 2) .. ", attackers in the air " .. table.getn(luaRemoveDeadsFromTable(M.SecWave or {}))) end
end
