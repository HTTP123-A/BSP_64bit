-- IJN06: Ryujo sunk in phase 2 and the last wave shot down
local a
return function()
	if Mission.MissionPhase == 2 and not a then a = P.t(); P.kill(Mission.JapCV[6]) end
	if a and P.t() > a + 40 then for _, u in ipairs(P.alive(0)) do if IsPlane and false then end end if Mission.AttkWave then P.sink(Mission.AttkWave) end if Mission.FinalWave then P.sink(Mission.FinalWave) end end
	if P.t() == 890 then P.check(P.is("primary", 3) == "open", "phase " .. tostring(Mission.MissionPhase) .. ", primary 2 " .. P.is("primary", 2) .. ", primary 3 " .. P.is("primary", 3)) end
end
