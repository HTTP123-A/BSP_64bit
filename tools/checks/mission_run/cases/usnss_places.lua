-- USNSS: one ship of a place was sunk before its fleet is seen: the others still attack
return function()
	local t = P.t()
	if t == 60 then P.kill(Mission.LocFleets[4][2]) end
	if t == 70 then P.sink(Mission.InitAttackers) end
	if t == 130 then local m = GetPosition(Mission.LocFleets[4][1]); P.put(Mission.AlaskaGrp[1], m.x + 5000, m.z) end
	if t == 140 then P.check(Mission.AtkStatus[4], "attack of the fleet at place 4: " .. tostring(Mission.AtkStatus[4])); P.stop() end
end
