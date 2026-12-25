-- LOMP08: won by a flight of Lightnings at the meeting point and Yamamoto shot down
return function()
	if P.t() == 1 then local old = GetSquadronPlanes; GetSquadronPlanes = function(u) local l = old(u); return l[1] and { l[1].ID } or {} end end		-- the game gives the names of the planes, the stub the planes
	local t = P.t()
	if t == 50 then P.put(Mission.KillerFlight, 0, 11990) end
	if Mission.Stage == 2 and not Mission.x then Mission.x = t end
	if Mission.x and t == Mission.x + 15 then P.sink(Mission.Yamamoto) P.sink(Mission.Escorts) end
	if Mission.Stage == 3 and not Mission.y then Mission.y = t end
	if Mission.y and t > Mission.y + 25 and math.mod(t,40)==0 then if t > Mission.y + 90 then P.sink(Mission.Cargos) else P.kill(Mission.PlayerBomber) end end
end
