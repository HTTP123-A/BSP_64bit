-- JM12: all bases are taken, the big ships and the transports are lost, then the ABDACOM force is sunk: the mission ends as won
local at
P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	local t = P.t()
	if not at and P.is("primary", 3) == "open" and P.is("primary", 2) == "open" then at = t; for _, b in pairs(Mission.CommandBuildings) do P.capture(b, 1) end end
	if not at and P.is("primary", 2) == "open" and t == 30 then P.capture(Mission.CommandBuildings[1], 1) end
	if at and t == at + 10 then P.sink(Mission.IJNCapital) end
	if at and t == at + 20 then P.sink(Mission.ABDACOM) end
	if at and t == at + 200 then P.stop() end
end
