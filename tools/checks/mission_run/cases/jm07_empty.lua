-- JM07: both bases taken, then the empty transports are sunk: not lost
P.last(function() P.check(P.is("primary", 2) == "completed" and P.ends() == "", "primary 2 " .. tostring(P.is("primary", 2)) .. ", ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 520 then for _, h in pairs(Mission.HQs) do P.capture(h, 1) end end
	if t == 540 then P.sink(Mission.Troops) end
	if t == 560 then P.stop() end
end
