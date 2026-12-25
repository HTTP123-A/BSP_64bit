-- USN01: the first dive bombers drop their bombs and miss the convoy leader: the main attack comes all the same
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if t == 10 then P.last(function() P.check(Mission.MainAttack ~= nil, "the main attack " .. (Mission.MainAttack and "came" or "never came")) end) end
	if t == 200 then P.stop() end
	if Mission.MissionPhase == 1 then P.sink(Mission.MavisGang) end
end
