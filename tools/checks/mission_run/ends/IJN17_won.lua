-- IJN17: won by the four headquarters taken, without sinking one enemy carrier
-- IJN17: win without sinking one enemy carrier: secondary 1 "Destroy all enemy carriers!"
local step = 0
return function()
	if P.t() == 90 then P.put("Emily1", -44660, 48000) end
	if step == 0 and Mission.MissionPhase == 2 and P.is("primary", 2) == "open" then step = 1; P.check(P.is("primary", 1) == "completed", "phase 2: primary1 " .. P.is("primary", 1)); P.sink(Mission.TulagiStuff) end
	if step == 1 and Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then step = 2; at = P.t(); P.capture(Mission.HQs[1], 1) end
	if step == 2 and P.t() == at + 200 then for i = 2, 4 do P.capture(Mission.HQs[i], 1) end end
	if P.ended() and step < 9 then step = 9; local n = 0; for _, u in ipairs(P.alive(0)) do if u.Class.Type == "MotherShip" then n = n + 1 end end
		P.check(not (n > 0 and P.is("secondary", 1) == "completed"), "end: enemy carriers afloat " .. n .. ", secondary1 " .. tostring(P.is("secondary", 1)) .. ", primary1 " .. P.is("primary", 1)) end
end
