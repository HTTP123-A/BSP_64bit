-- USNAS: won by the hunt for the submarines, phase by phase
return function()
	local t = P.t()
	if t == 60 then for i,u in pairs(Mission.Transports) do P.put(u, 2500, -4000) end end
	if P.is("primary", 2) == "open" and not Mission.x then Mission.x = t end
	if P.is("primary", 3) == "open" and not Mission.y then Mission.y = t end
	if Mission.y and t == Mission.y + 200 then P.kill("Shinano") end
	if t == 1100 then P.stop() end
end
