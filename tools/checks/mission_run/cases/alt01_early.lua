-- ALT01: the first battle group is sunk before Taiho arrives: Yorktown and the last phase still have to come
return function() local t = P.t()
	if t == 100 then luaBattleGrpReported() end
	if t == 115 then P.sink(Mission.BattleGrp) end
	if t == 400 then P.check(P.is("primary", 4) == "open", "primary 4 " .. tostring(P.is("primary", 4))) P.stop() end
end
