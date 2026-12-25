-- PRCP05: the St. Lo is lost: the avengers of the Gambier Bay come all the same
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if P.is("primary",1) == "open" and once("a") then end
	if Mission.a and t == Mission.a + 10 then local m = GetPosition(Mission.Airfield); P.put(Mission.Atlanta, m.x + 1500, m.z) end
	if P.is("primary",4) == "open" and once("b") then end
	if Mission.b and t == Mission.b + 60 then P.kill(Mission.Airfield); P.sink(Mission.NagatoTargets) end
	if P.is("primary",2) == "open" and once("c") then P.kill(Mission.StLo) end
	if Mission.c and t == Mission.c + 20 then P.sink(Mission.Shipyards); P.sink(Mission.KongoFleet) end
	if P.is("primary",3) == "open" and once("d") then end
	if Mission.d and t == Mission.d + 20 then P.kill(Mission.Musashi) end
	if t == 1 then P.last(function() P.check(P.ends() == "won", "ended: " .. P.ends() .. ", primary 3 " .. P.is("primary", 3)) end) end
end
