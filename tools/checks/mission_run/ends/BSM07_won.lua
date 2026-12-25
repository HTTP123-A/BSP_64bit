-- BSM07: won by the submarine left alone
return function()
	local t = P.t()
	if t == 5 then P.put(Mission.Houston, -763, -7124) end
	if t < 200 and Mission.Houston then P.put(Mission.Houston, -763, -7124) end
	if t == 200 then P.put(Mission.Houston, 2300, -1752) end
	if math.mod(t, 5) ~= 0 then return end
	if Mission.MissionPhase == 2 and t > 240 then P.sink(Mission.HaguroGang) end
	if P.is("primary", 3) == "open" then P.kill("Haruna") end
end
