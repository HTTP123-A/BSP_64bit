-- IJN04: every Japanese squadron of phase 1 is lost, one target lives
local a
P.last(function() P.check(P.ended() ~= nil, "primary 1 " .. tostring(P.is("primary", 1)) .. ", end " .. tostring(P.ended())) end)
return function()
	if P.t() >= 60 and Mission.MissionPhase == 1 and not a then a = true; P.sink(P.alive(1)) end
end
