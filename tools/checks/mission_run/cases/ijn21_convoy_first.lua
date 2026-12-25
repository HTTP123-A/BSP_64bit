-- IJN21: the convoy reaches the nav point ("Reach the Nav Point or kill all 4 submarines!") while the first two submarines are alive
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; at = P.t(); local p = GetPosition(Mission.CargoEscape); for _, u in pairs(Mission.CargoGang) do P.put(u, p.x + 200, p.z) end end
	if s == 1 and P.t() == at + 400 then P.check(Mission.Yamato ~= nil, "phase " .. Mission.MissionPhase .. ", Yamato " .. tostring(Mission.Yamato) .. ", primary2 " .. P.is("primary", 2)); if Mission.USNPhaseTwo then P.sink(Mission.USNPhaseTwo) end end
	if s == 1 and P.t() == at + 1000 then P.check(Mission.MissionPhase == 3 or P.ended(), "American ships sunk, phase " .. Mission.MissionPhase .. ", ended " .. tostring(P.ended())) end
end
