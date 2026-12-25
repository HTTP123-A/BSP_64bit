-- IJN02: Force Z sunk while the opening bombers still fly
local a
return function()
	if P.t() >= 80 and Mission.MissionPhase == 1 and not a then a = true; P.sink(P.alive(0, "BattleShip")); P.sink(P.alive(0, "Cruiser")); P.sink(P.alive(0, "Destroyer")) end
	if P.t() == 300 then P.check(P.is("primary", 3) == "open", "primary 3 " .. tostring(P.is("primary", 3)) .. ", phase " .. tostring(Mission.MissionPhase)) end
end
