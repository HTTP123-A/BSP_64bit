-- USN03: one Japanese carrier is sunk before "Locate and sink the Japanese carriers" is given, then a normal win
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if Mission.ForceBSpawned and not Mission.fm then Mission.fm = t; for _, u in pairs(Mission.SlowForce) do JoinFormation(u, Mission.SlowForce[1]) end end		-- the scene has them in one formation, the stub does not
	if t == 20 then P.kill("Akagi") end
	if t > 60 and math.mod(t, 2) == 0 then
		for _, u in pairs(P.goals("primary")) do if u.ID and u.Party == 1 and not u.Dead then P.kill(u) return end end
		if P.is("primary", 2) == "open" and Mission.Submarines then P.sink(Mission.Submarines) end
		if P.is("primary", 3) == "open" then if Mission.fm and t > Mission.fm + 40 then P.kill("Hermes") else P.put("Hermes", 2859, 19880) end end
	end
end
