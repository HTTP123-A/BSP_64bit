-- JM09: "Destroy all enemy warships!" with North Carolina still afloat is not done
return function() local t = P.t()
	if t == 60 then Mission.MissionPhase = 0; luaMoveToPh2() end
	if t == 90 then CountdownCancel(); luaMoveToPh4() end
	if t == 130 then for _, u in ipairs(P.alive(0)) do if u ~= Mission.NorthCal and u.Class.Type ~= "AirField" then P.kill(u) end end end
	if t == 150 then P.check(P.is("primary", 4) == "open" and not Mission.NorthCal.Dead, "primary 4 " .. tostring(P.is("primary", 4))) P.kill(Mission.NorthCal) end
	if t == 160 then P.check(P.is("primary", 4) == "completed", "and with her sunk: " .. tostring(P.is("primary", 4))) P.stop() end
end
