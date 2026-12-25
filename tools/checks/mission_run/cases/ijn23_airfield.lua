-- IJN23: one airfield is destroyed during the first wave, one in the preparation time (EARLY)
local s = 0
local EARLY = false
return function()
	if EARLY and P.t() == 60 then P.kill(Mission.JapAirfields[2]) end
	if EARLY and P.t() == 90 then P.check(P.is("secondary", 1) == "failed", "airfield destroyed in the preparation time, secondary1 " .. P.is("secondary", 1)) end
	if s == 0 and Mission.MissionPhase == 2 then s = 1; at = P.t(); P.check(P.is("secondary", 1) ~= "completed", "before the first wave: secondary1 " .. P.is("secondary", 1)); P.sink(Mission.JapAirfields) end
	if s == 1 and P.t() == at + 60 then s = 2; P.check(P.is("secondary", 1) == "failed", "all airfields destroyed, secondary1 " .. P.is("secondary", 1)) end
end
