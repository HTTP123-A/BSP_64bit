-- LOMP05: the second and the third carrier are sunk while the Hornet still has to be scuttled; she is scuttled later: won once, no main objective open
local s, at = 0, 0
P.last(function() P.check(P.ends() == "won" and P.is("primary", 4) == "completed", "ended " .. P.ends() .. ", Scuttle the USS Hornet " .. tostring(P.is("primary", 4))) end)
return function()
	local t = P.t()
	if s == 0 and IsListenerActive("hit", "Listerner_HornetBombed") then P.damage(Mission.Hornet, 0.3); s = 1 end			-- her attackers are there and one hits
	if s == 1 and P.is("primary", 4) == "open" then s = 2; at = t; P.kill("Shokaku"); P.kill("Zuikaku") end
	if s == 2 and t > at + 3 then s = 3; P.kill("Zuiho") end
	if s == 3 and t > at + 30 then s = 4; P.damage(Mission.Hornet, 0.2) end
end
