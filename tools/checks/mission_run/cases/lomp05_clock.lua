-- LOMP05: two carriers are sunk, the Hornet is never scuttled: her clock runs out, lost, and only lost
local s, at = 0, 0
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function()
	local t = P.t()
	if s == 0 and IsListenerActive("hit", "Listerner_HornetBombed") then P.damage(Mission.Hornet, 0.3); s = 1 end			-- her attackers are there and one hits
	if s == 1 and P.is("primary", 4) == "open" then s = 2; P.kill("Shokaku"); P.kill("Zuikaku") end
end
