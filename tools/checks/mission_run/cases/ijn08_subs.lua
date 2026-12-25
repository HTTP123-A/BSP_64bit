-- IJN08: all three submarines lost in phase 1
local a
P.last(function() P.check(P.ended() ~= nil, "phase " .. Mission.MissionPhase .. ", primary 1 " .. P.is("primary", 1) .. ", end " .. tostring(P.ended())) end)
return function()
	if P.t() >= 80 and Mission.MissionPhase == 1 and not a then a = true; P.sink(Mission.JapSubs) end
end
