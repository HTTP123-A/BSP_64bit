-- BSM04: the third bomber squadron is shot down: the fourth comes, and with that one gone too the mission is lost
local seen = {}
return function()
	local t = P.t()
	if t == 1 then Mission.Cat = GenerateObject("Zero") end		-- the stub has no class for the Wildcats of the scene
	if t == 20 then P.last(function() P.check(P.ends() == "lost" and Mission.AttackPhase == 4, "shot down " .. table.concat(seen, " ") .. ", squadron now " .. tostring(Mission.AttackPhase) .. ", ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if t == 400 then P.stop() end
	if math.mod(t, 5) ~= 0 then return end
	if Mission.MissionPhase == 1 and P.is("primary", 2) == "open" then P.kill("AirField"); luaFortressDroppedBombs() end
	if Mission.MissionPhase == 2 and Mission.AttackPhase >= 3 and Mission.CurrentAttacker and not Mission.CurrentAttacker.Dead then
		table.insert(seen, Mission.AttackPhase); P.kill(Mission.CurrentAttacker)
	end
end
