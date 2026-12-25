-- USNCV: the Iowa is lost before the Yamato fleet comes: the hidden objective is given all the same
return function()
	local t = P.t()
	if P.is("primary",1) == "open" then P.sink(Mission.CaptitalShipsTrgs) end
	if Mission.MissionPhase == 2 and P.is("primary",3) == "open" then P.sink(Mission.Attackers) end
	if P.is("primary",6) == "open" and not Mission.c then Mission.c = t end
	if Mission.c and t == Mission.c + 10 then local n = 0; for i, u in pairs(Mission.JapCVs) do if n < 7 then n = n + 1; P.kill(u) end end; P.kill(FindEntity("Iowa")) end
	if Mission.c and t == Mission.c + 100 then P.check(P.is("hidden", 1) == "open" and table.getn(Mission.Targeteers) > 0, "hidden 1 " .. P.is("hidden", 1) .. ", ships with orders " .. table.getn(Mission.Targeteers)); P.stop() end
end
