-- MP931_IC2v2: co-op: a destroyer meets the reconnaissance plane, the four strike forces come and are sunk, the Nachi with them: won, by every seat
P.last(function()
	local n = 0; for i = 0, 7 do if P.seats[i] then n = n + 1 end end
	P.check(n == 8, "primary 2 " .. tostring(P.is("primary", 2)) .. ", primary 1 " .. tostring(P.is("primary", 1)) .. ", the Nachi came: " .. tostring(Mission.StrikeForce4Spawned or false) .. ", seats that won: " .. n)
end)
return function()
	local t = P.t()
	if t == 30 then local g = GetPosition(Mission.Catalina); P.put(Mission.PlayerUnits[1], g.x + 300, g.z) end
	if t > 60 and t == math.floor(t) then P.sink(Mission.StrikeForce1); P.sink(Mission.StrikeForce2); P.sink(Mission.StrikeForce3); if Mission.NachiAdded then P.sink(Mission.StrikeForce4) end end
	if t == 900 then P.stop() end
end
