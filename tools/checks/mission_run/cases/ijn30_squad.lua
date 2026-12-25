-- IJN30: the first squadron is lost on the way home
local s = 0
P.last(function() P.check(P.ended() ~= nil, "ended " .. tostring(P.ended()) .. ", primary 3 " .. tostring(P.is("primary", 3))) end)
return function()
	if Mission.MissionPhase == 1 and P.t() % 60 == 0 then P.sink(Mission.Attackers) end
	if s == 0 and Mission.MissionPhase == 2 and Mission.HitListTable and P.t() % 60 == 0 then for _, u in pairs(Mission.HitListTable) do P.damage(u, 0.3) end; for _, u in ipairs(P.alive(0)) do P.damage(u, 0.3) end end
	if s == 0 and Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then s = 1; at = P.t(); P.kill(Mission.EndFightas[1]) end
end
