-- IJN11: the supply ship is sunk in phase 1: the mission is lost
local a
P.last(function() P.check(P.ends() == "lost", "ends: " .. P.ends() .. ", phase " .. Mission.MissionPhase) end)
return function() if P.t() >= 60 and Mission.MissionPhase == 1 and not a then a = true; P.kill("SupplyCargo") end end
