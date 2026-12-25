-- IJN21: all transports are sunk in phase 1
P.last(function() P.check(P.ended() ~= nil, "phase " .. Mission.MissionPhase .. ", cargo left " .. table.getn(luaRemoveDeadsFromTable(Mission.CargoTrgs)) .. ", ended " .. tostring(P.ended())) end)
return function()
	if P.t() == 100 then P.sink(Mission.CargoTrgs) end
end
