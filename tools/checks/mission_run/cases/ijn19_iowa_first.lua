-- IJN19: phase 3: the southern group (Iowas) is sunk before it reaches z = 2000; then the rest of the wave; phase 4: the whole American fleet
local s = 0
return function()
	if s == 0 and Mission.InitAttackSpawned and P.t() == 100 then s = 1; P.sink(Mission.AttackWave) end
	if s == 1 and Mission.MissionPhase == 2 and P.is("primary", 2) == "open" and Mission.SubGang and P.t() == 340 then s = 2; P.put("Kongo", 5700, 5700) end
	if s == 2 and Mission.MissionPhase == 3 and Mission.WaveOneActive then s = 3; P.sink(Mission.IowaGang) end
	if s == 3 and P.t() % 60 == 0 and P.t() > 400 then s = 4; P.check(Mission.ShinanoHere == true, "phase 3, Iowas sunk: Shinano here " .. tostring(Mission.ShinanoHere)); P.sink(Mission.NorthCalGang) end
	if s == 4 and Mission.MissionPhase == 4 and P.is("primary", 3) == "open" then s = 5; at = P.t(); P.sink(Mission.USFleet) end
	if s == 5 and P.t() == at + 300 then P.check(P.ended() ~= nil, "phase 4, American fleet sunk: ended " .. tostring(P.ended()) .. ", primary3 " .. P.is("primary", 3)) end
end
