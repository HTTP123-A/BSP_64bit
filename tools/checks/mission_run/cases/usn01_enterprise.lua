-- USN01: the Enterprise is sunk by the Nells in the last phase
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if Mission.MissionPhase == 1 then P.sink(Mission.MavisGang) end
	if IsListenerActive("hit", "ConLeadListener") then P.damage("Convoy1", 0.5) end
	if Mission.MainAttackHere then P.sink(Mission.Convoy) end
	if P.is("primary", 3) == "open" then P.kill("Enterprise") end
end
