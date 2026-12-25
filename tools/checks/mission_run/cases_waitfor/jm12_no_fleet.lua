-- JM12: all bases are taken, then the last ship of the fleet is lost: lost, not a standstill
local at
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	local t = P.t()
	if not at and P.is("primary", 2) == "open" and t == 30 then P.capture(Mission.CommandBuildings[1], 1) end
	if not at and P.is("primary", 3) == "open" and P.is("primary", 2) == "open" then at = t; for _, b in pairs(Mission.CommandBuildings) do P.capture(b, 1) end end
	if at and t == at + 10 then P.sink(Mission.PlayerFleet) end
	if at and t == at + 120 then P.stop() end
end
