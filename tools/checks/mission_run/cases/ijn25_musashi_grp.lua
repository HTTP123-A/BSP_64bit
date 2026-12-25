-- IJN25: phase 2: the Musashi group is lost during the first wave: the western group of the second one still attacks somebody
local s = 0
return function()
	if s == 0 and P.t() == 90 then s = 1; P.sink(Mission.CVTrgs) end
	if s == 1 and Mission.WaveOneHere then s = 2; P.sink(Mission.MusashiGrp); P.sink(Mission.AttackGrp) end
	if s == 2 and Mission.AttackWaves == 2 and Mission.WaveTwoHere then s = 3; local o = GetProperty(luaRemoveDeadsFromTable(Mission.WestOut)[1], "unitcommand"); P.check(o == "attackmove", "order of the group: " .. tostring(o)); P.stop() end
end
