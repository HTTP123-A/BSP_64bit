-- WW2DMST: Hood sunk by gunfire without the magazine step: Prince of Wales has to turn away 5 minutes later
return function() local t = P.t()
	if t == 60 then P.kill(Mission.Hood) end
	if t == 400 then P.check(Mission.PoWOff, "Prince of Wales turns away: " .. tostring(Mission.PoWOff)) P.stop() end
end
