-- USNCV: the Hornet is lost before the enemy carriers come: they still get their orders
return function()
	local t = P.t()
	if P.is("primary",1) == "open" then P.sink(Mission.CaptitalShipsTrgs) end
	if Mission.MissionPhase == 2 and P.is("primary",3) == "open" then P.sink(Mission.Attackers) end
	if t == 1 then local old = NavigatorMoveToRange; NavigatorMoveToRange = function(u, ...) if u.Name == Mission.lead then Mission.sent = true end return old(u, ...) end end
	if Mission.MissionPhase == 3 and not Mission.b then Mission.b = t; Mission.lead = Mission.HakuGang[1].Name; P.kill(FindEntity("Hornet")) end
	if P.is("primary",4) == "open" then P.check(Mission.sent, "the carriers were sent: " .. tostring(Mission.sent)); P.stop() end
end
