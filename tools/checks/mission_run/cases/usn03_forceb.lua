-- USN03: all five carriers are sunk before the clock of "Defend Force B" is out: won, and that objective is done
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won" and P.is("primary", 4) == "completed", "ended " .. P.ends() .. ", Defend Force B " .. tostring(P.is("primary", 4))) end) end
	if Mission.ForceBSpawned and not Mission.fm then Mission.fm = t; for _, u in pairs(Mission.SlowForce) do JoinFormation(u, Mission.SlowForce[1]) end end		-- the scene has them in one formation, the stub does not
	if t > 60 and math.mod(t, 2) == 0 then
		if P.is("primary", 5) == "open" or P.is("primary", 4) ~= "open" then for _, u in pairs(P.goals("primary")) do if u.ID and u.Party == 1 and not u.Dead then P.kill(u) return end end end
		if P.is("primary", 2) == "open" and Mission.Submarines then P.sink(Mission.Submarines) end
		if P.is("primary", 3) == "open" then P.put("Hermes", 2859, 19880); if Mission.fm and t > Mission.fm + 40 then P.kill("Hermes") end end
	end
end
