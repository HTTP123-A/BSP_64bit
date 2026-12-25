-- JM09: all Kikkas and cruisers are gone before two capital ships are sunk: lost
P.last(function() P.check(P.ends() == "lost", "ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 60 then Mission.MissionPhase = 0; luaMoveToPh2() end
	if t == 90 then CountdownCancel(); luaMoveToPh3() end
	if t == 120 then P.sink(Mission.InitCruisers); P.sink(Mission.Kikkas) end
	if t == 220 then P.stop() end
end
