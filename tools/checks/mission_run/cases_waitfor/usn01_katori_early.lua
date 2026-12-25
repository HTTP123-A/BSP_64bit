-- USN01: the Katori is sunk long before she is spotted: no error at every check of the objectives, no film of her, the mission is won
local n = 0
P.last(function() P.check(P.ends() == "won" and P.errors() == 0 and not Mission.KatMoviePlayed, "ended " .. P.ends() .. ", errors " .. P.errors()) end)
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if t == 30 then P.kill("Katori") end
	if t > 90 and Mission.MissionPhase == 1 then P.sink(Mission.MavisGang) end
	if IsListenerActive("hit", "ConLeadListener") then P.damage("Convoy1", 0.8, "BOMB") end
	if Mission.MainAttackHere then n = n + 1; if n > 20 then P.sink(Mission.Convoy) end end
	if P.is("primary", 3) == "open" then P.sink(Mission.Nells) end
end
