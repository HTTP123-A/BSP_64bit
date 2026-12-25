-- JM12: all bases taken with the ABDACOM force afloat: that objective is still open; with it sunk the mission is won
return function() local t = P.t()
	if t == 60 then P.capture(Mission.CommandBuildings[1], 1) end
	if t == 100 then for _, h in pairs(Mission.CommandBuildings) do P.capture(h, 1) end end
	if t == 120 then P.check(P.is("primary", 3) == "open" and P.is("primary", 2) == "completed" and P.ends() == "", "primary 3 " .. tostring(P.is("primary", 3)) .. ", ends: " .. P.ends()) P.sink(Mission.Transports); P.sink(Mission.ABDACOM) end
	if t == 140 then P.check(P.ends() == "won", "fleet sunk, ends: " .. P.ends()) P.stop() end
end
