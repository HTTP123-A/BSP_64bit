-- USNCV: the Skyraiders have dropped every bomb, one squadron is kept in the air and big ships still float: lost
local at
P.last(function() P.check(P.ends() == "lost" and P.t() >= at + 180, "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	if not at and P.is("primary", 1) == "open" and table.getn(Mission.AD2Grp) > 0 then
		at = P.t(); P.kill(Mission.CaptitalShipsTrgs[1])
		for i, u in pairs(Mission.AD2Grp) do if i > 1 then P.kill(u) else P.empty(u) end end
	end
end
