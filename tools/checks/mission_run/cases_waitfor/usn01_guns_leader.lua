-- USN01: only guns on the leader, down to the floor of SetInvincible, the bombs still aboard: the main attack comes, all 6 ships can be sunk, the mission is won
local at
P.last(function() P.check(P.ends() == "won" and P.is("primary", 2) == "completed", "ended " .. (P.ends() == "" and "never" or P.ends()) .. ", convoy " .. tostring(P.is("primary", 2))) end)
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if Mission.MissionPhase == 1 then P.sink(Mission.MavisGang) end
	if not at and IsListenerActive("hit", "ConLeadListener") then at = t; P.damage("Convoy1", 0.1, "MACHINEGUN") end
	if at and t == at + 10 and not Mission.MainAttack then P.stop() end
	if Mission.MainAttackHere then P.sink(Mission.Convoy) end
	if P.is("primary", 3) == "open" then P.sink(Mission.Nells) end
end
