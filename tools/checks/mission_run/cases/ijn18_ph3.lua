-- IJN18: phase 1 done with the convoy alive, phase 2 by the timer; then phase 3: LOSE=true sinks the player's fleet, false the enemy's
local LOSE = false
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" and P.t() > 60 then s = 1; for _, u in pairs(Mission.JapShips) do P.put(u, -1500, 2500) end end
	if s == 1 and Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then s = 2; at = P.t(); if LOSE then P.sink(Mission.ShinanoGang); P.sink(Mission.JapShips) else P.sink(Mission.USNShips) end end
	if s == 2 and (P.ended() or P.t() > at + 300) then s = 3
		local n = 0; for _, u in ipairs(Mission.Convoy) do if not u.Dead then n = n + 1 end end
		local j = 0; for _, u in ipairs(P.alive(1)) do if P.KIND == nil and u.Class and u.Class.Type ~= "LandFort" then j = j + 1 end end
		P.check(P.ended() ~= nil, "ended " .. tostring(P.ended()) .. ", own units left " .. j)
		P.check(not (n > 0 and P.is("secondary", 1) == "completed"), "convoy ships afloat " .. n .. ", secondary1 " .. tostring(P.is("secondary", 1))) end
end
