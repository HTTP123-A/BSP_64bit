-- JM02: the fighters are shot down so late that the bombers have Force Z in sight before the script listens: "Search for Force Z!" is done all the same
P.last(function() P.check(P.is("primary", 3) == "completed", "primary 3 " .. tostring(P.is("primary", 3)) .. ", ends " .. P.ends()) end)
return function()
	local t = P.t(); if math.mod(t, 5) ~= 0 then return end
	if P.is("primary", 2) == "open" and t >= 280 then P.sink(Mission.Fighters)
	elseif P.is("primary", 3) == "open" then for _, u in ipairs(Mission.Bombers) do PilotMoveTo(u, Mission.POW) end
	elseif P.is("primary", 3) == "completed" or P.ended() then P.stop() end
end
