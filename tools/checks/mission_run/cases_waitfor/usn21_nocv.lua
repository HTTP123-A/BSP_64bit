-- USN21: all six carriers are sunk in the third phase: lost
local done
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	local t = P.t()
	if P.is("primary", 1) == "open" and t > 60 then P.sink(Mission.PhOneTrgs) end
	if P.is("primary", 2) == "open" then for _, u in pairs(Mission.CenterForce) do P.damage(u, 0.5) end end
	if P.is("primary", 3) == "open" and not done then done = t; if "nocv" == "nocv" then P.sink(Mission.USCV) else P.kill("Intrepid"); P.kill("Cabot") end end
	if "nocv" ~= "nocv" and done and t == done + 5 then P.kill("Musashi") end
	if P.is("primary", 4) == "open" then P.sink(Mission.KamikazeWave) end
	if done and t == done + 200 then P.stop() end
end
