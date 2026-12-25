-- IJN38: the Zuiryu and the Shokaku are sunk in phase 1 (allowed, five carriers are left): phase 2 has to come
local s = 0
P.last(function() P.check(P.is("primary", 2) ~= "never", "phase " .. tostring(Mission.MissionPhase) .. ", primary2 " .. tostring(P.is("primary", 2)) .. ", ended " .. tostring(P.ended())) end)
return function()
	if s == 0 and P.is("primary", 4) == "open" then s = 0.5; luaIowaMovie() end
	if s == 0.5 and P.is("primary", 1) == "open" then s = 1; at = P.t(); P.kill("Zuiryu"); P.kill("Shokaku") end
	if s == 1 and P.t() > at + 10 then s = 2; at = P.t(); P.sink(Mission.CapitalShips) end
	if s == 2 and P.t() > at + 90 then s = 3; P.stop() end
end
