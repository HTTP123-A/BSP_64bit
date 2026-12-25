-- JM08: the US troops hold the headquarters when the last transport plane falls: lost, not won
P.last(function() P.check(P.ends() == "lost", "ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 90 then P.capture(Mission.CommandBuilding, 0); Mission.Dakota = {}; luaDelay(Victory, 2) end
	if t == 120 then P.stop() end
end
