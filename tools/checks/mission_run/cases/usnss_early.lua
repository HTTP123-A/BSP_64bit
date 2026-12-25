-- USNSS: ships of the places and the strike forces are sunk before the last ship of the first attack: the mission can still be won
return function()
	local t = P.t()
	if t == 60 then P.sink(Mission.LocFleets[3]); P.sink(Mission.CounterStrikers); P.kill(Mission.LocFleets[4][2]) end
	if t == 100 then P.sink(Mission.InitAttackers) end
	if t == 130 then local m = GetPosition(Mission.LocFleets[4][1]); P.put(Mission.AlaskaGrp[1], m.x + 5000, m.z) end
	if t == 160 then for i = 1, 6 do P.sink(Mission.LocFleets[i]) end end
	if t == 200 then P.check(P.ends() == "won", "ended: " .. P.ends() .. ", places secured " .. Mission.LocsSecured .. ", primary 3 " .. P.is("primary", 3)); P.stop() end
end
