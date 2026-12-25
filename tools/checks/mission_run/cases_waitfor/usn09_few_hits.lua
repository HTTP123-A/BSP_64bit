-- USN09: the first wave hits the Hornet only twice and has nothing left: the attack on the Enterprise comes all the same
local at
return function()
	local t = P.t()
	if Mission.MissionPhase == 1 then
		if t > 30 and not Mission.zz then P.put(Mission.ScoutBomba, -14526, 17000) end
		if IsListenerActive("hit", "ZuihoHit") then Mission.zz = 1; P.damage("Zuiho", 0.8) end
		if not at and IsListenerActive("hit", "HornetHit") and table.getn(Mission.MovieValTB) > 0 then
			at = t; P.damage("Hornet", 0.8, "BOMB"); P.damage("Hornet", 0.7, "TORPEDO")
			for _, u in pairs(Mission.MovieValTB) do P.empty(u) end
		end
	end
	if at and t == at + 20 then P.check(IsListenerActive("hit", "HornetHit"), "the bombs on their way are waited for") end
	if at and t == at + 240 then
		P.check(Mission.CheckPh1Time and P.is("primary", 1) == "open" and table.getn(Mission.BigEAttackers) > 0, "primary 1 " .. tostring(P.is("primary", 1)) .. ", attackers " .. table.getn(Mission.BigEAttackers or {}))
		P.stop()
	end
end
