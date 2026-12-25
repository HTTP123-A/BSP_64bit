-- IJN07: lost by the Siegfried sunk after the Germans are found
-- STUB GAP: the recon listener is not called for the Germans, so the plan calls what it would call when the Azuma is beside them
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function()
	if P.t() == 60 then P.put("Azuma", 6500, 3000); P.put("Zao", 6300, 3000) end
	if P.t() == 90 and P.is("primary", 1) == "open" then luaKrautSpotted() end
	if P.is("primary", 4) == "open" then P.kill("Siegfried") end
end
