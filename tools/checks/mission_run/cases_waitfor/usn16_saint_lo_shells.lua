-- USN16: the Center Force turns away and its last shells hit the Saint Lo before the film of her end: the kamikazes come all the same
local floor, had, back = nil, false, nil
local inv = SetInvincible
SetInvincible = function(u, v) if Mission and u and u == Mission.SaintLo then floor = v; if v == 0.2 then had = true end end return inv(u, v) end
P.last(function() P.check(false, "no kamikazes, the Saint Lo " .. (Mission.SaintLo.Dead and "sunk" or "afloat")) end)
return function()
	local t = P.t()
	if math.mod(t, 1) == 0 and not back then
		if t == 5 then for _, u in pairs(Mission.Taffy) do JoinFormation(u, Mission.CVs[1]) end end
		if Mission.CenterForce and not Mission.fo then Mission.fo = 1; for _, u in pairs(Mission.CenterForce) do JoinFormation(u, Mission.CenterForce[1]) end end
		if P.is("primary", 1) == "open" then Mission.SqLaunched = 6 end
		if P.is("primary", 3) == "open" then for _, u in pairs(Mission.CenterForce) do P.damage(u, 0.4) end end
	end
	if had and P.is("primary", 3) == "completed" and not Mission.SaintLoKiller and not floor and not Mission.SaintLo.Dead then P.kill("Saint Lo") end      -- guns stop at a floor
	if P.is("primary", 4) == "open" and not back then back = t end
	if back and t == back + 5 then P.last(function() end); P.check(Mission.SaintLo.Dead and true or false, "the kamikazes are there, the Saint Lo " .. (Mission.SaintLo.Dead and "sunk" or "afloat")); P.stop() end
end
