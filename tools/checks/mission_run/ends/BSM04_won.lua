-- BSM04: won by the usual way: both raids, then the landing beaten off
return function()
	local t = P.t()
	if t == 1 then Mission.Cat = GenerateObject("Zero") end
	if math.mod(t, 5) ~= 0 then return end
	if Mission.MissionPhase == 1 and P.is("primary", 2) == "open" then P.kill("AirField"); luaFortressDroppedBombs() end
	if Mission.MissionPhase == 2 and Mission.AttackPhase >= 2 and P.is("primary", 3) == "open" then P.kill("Tone") end
	if P.is("primary", 5) == "open" then P.kill("Fuso") end
end
