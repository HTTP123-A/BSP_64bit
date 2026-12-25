-- BSM01: the player's plane is shot down in the last part: lost
local at
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends() .. ", phase " .. tostring(Mission.MissionPhase)) end)
return function()
	local t = P.t()
	if P.is("primary", 1) == "open" then local g = GetPosition(Mission.Phoenix); P.put(Mission.Henry, g.x + 100, g.z) end
	if P.is("primary", 3) == "open" and Mission.MiniSub and not Mission.MiniSub.Dead then P.damage(Mission.MiniSub, 0.9) end
	if Mission.MissionPhase == 4 and Mission.Donald and not Mission.Donald.Dead then at = at or t; if t > at + 5 then P.kill(Mission.Donald) end end
end
