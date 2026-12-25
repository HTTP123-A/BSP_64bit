-- USN08: the whole Aoba group is sunk before it is reached; then a normal win
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if t == 60 then P.sink(Mission.AobaGrp) end
	if t > 100 and Mission.MissionPhase == 2 and P.is("primary", 2) == "open" then P.sink(Mission.AobaGrp) end
	if Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then P.sink(Mission.Convoy) end
end
