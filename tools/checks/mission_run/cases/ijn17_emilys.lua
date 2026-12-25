-- IJN17: all three Emilys are shot down before one of them has seen a fleet: the mission has to end
P.last(function() P.check(P.ended() ~= nil, "phase " .. tostring(Mission.MissionPhase) .. ", ended " .. tostring(P.ended()) .. ", primary1 " .. tostring(P.is("primary", 1))) end)
return function()
	if P.t() == 90 then P.sink(Mission.EmilyGang) end
end
