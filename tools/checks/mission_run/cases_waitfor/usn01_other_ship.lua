-- USN01: the bombs hit another ship of the convoy, not the leader: the main attack comes and the film shows the ship that was hit
local at
P.last(function()
	local film = Mission.MovieCallbackParameters and Mission.MovieCallbackParameters.tab
	P.check(Mission.MainAttack ~= nil and film[1].target == Mission.Convoy[4], "main attack " .. (Mission.MainAttack and "came, film of " .. tostring(film[1].target.Name) or "never came"))
end)
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if Mission.MissionPhase == 1 then P.sink(Mission.MavisGang) end
	if not at and IsListenerActive("hit", "ConLeadListener") then at = t; P.damage(Mission.Convoy[4], 0.8, "BOMB") end
	if at and t == at + 8 then P.stop() end
end
