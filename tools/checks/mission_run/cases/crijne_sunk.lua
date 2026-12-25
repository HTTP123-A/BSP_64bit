-- CRIJNE: the ship is sunk: lost
P.last(function() P.check(P.ends() == "lost", "ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 60 then P.kill(Mission.Cringe) end
	if t == 120 then P.stop() end
end
