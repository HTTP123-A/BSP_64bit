-- IJN18: phase 1: every ship of the player is sunk
P.last(function() P.check(P.ended() ~= nil, "phase " .. tostring(Mission.MissionPhase) .. ", ships left " .. table.getn(luaRemoveDeadsFromTable(Mission.JapShips)) .. ", ended " .. tostring(P.ended())) end)
return function()
	if P.t() == 120 then P.sink(Mission.JapShips) end
end
