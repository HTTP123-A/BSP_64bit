-- USN06: bombers shot down and both carriers sunk with the airfield standing: lost
local at
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	if not at and P.is("primary", 1) == "open" then
		at = P.t()
		for i = 1, 8 do P.kill("SBD" .. i) end
		P.sink(Mission.USCarria)
	end
end
