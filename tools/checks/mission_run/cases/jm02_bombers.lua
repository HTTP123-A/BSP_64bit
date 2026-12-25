-- JM02: the last bombers are shot down after both battleships are sunk: not lost
P.last(function() P.check(not string.find(P.ends(), "lost"), "ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 60 then Mission.BBs = Mission.BBs or {}; P.sink(Mission.BBs); Mission.Bombers = {}; CheckBomberStatus2() end
	if t == 90 then P.stop() end
end
