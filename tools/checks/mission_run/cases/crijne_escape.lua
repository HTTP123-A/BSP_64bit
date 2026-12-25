-- CRIJNE: one Japanese ship is sunk and gone, then the ship reaches the escape point: won, and once
P.last(function() P.check(P.ends() == "won", "ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 60 then P.kill(Mission.IJNUnits[1]) end
	if t == 100 then local e = GetPosition(FindEntity("Escape")); for _, u in ipairs(P.alive(1)) do P.put(u, e.x - 20000, e.z - 20000) end P.put(Mission.Cringe, e.x, e.z) end
	if t == 150 then P.stop() end
end
