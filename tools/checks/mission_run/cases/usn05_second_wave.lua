-- USN05: the only wave against the Yorktown is shot down without a hit: another has to come, or phase 3 never ends
local s = 0
local hit = AddListener; AddListener = function(k, id, t) if id == "YKHit" then listening = true end return hit(k, id, t) end
return function()
	if P.is("primary", 1) == "open" then P.sink(Mission.PhOnePlanes) end
	if s == 0 and P.is("primary", 2) == "open" then s = 1; P.sink(Mission.Ph2Trgs) end
	if s < 3 and Mission.YKAttackers and Mission.MissionPhase == 3 then for _, u in pairs(Mission.YKAttackers) do if not u.Dead then u.seen = true; P.kill(u) end end end
	if s == 1 and listening then s = 3; at = P.t(); P.sink(Mission.YKAttackers); n = table.getn(Mission.YKAttackers) end
	if s == 3 and P.t() > at + 230 then s = 4; P.check(table.getn(Mission.YKAttackers) > n, "squadrons sent at the Yorktown: " .. n .. ", 230 s later " .. table.getn(Mission.YKAttackers) .. ", phase " .. Mission.MissionPhase); P.stop() end
end
