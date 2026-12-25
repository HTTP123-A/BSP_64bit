-- ESMP03: both destroyers that have to scuttle Hornet are sunk: lost
P.last(function() P.check(P.is("primary", 6) == "failed" and P.ends() == "lost", "primary 6 " .. tostring(P.is("primary", 6)) .. ", ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 60 then for _, k in ipairs({"HornetFleetEscorts", "EnterpriseFleet", "SoDakFleet"}) do Mission[k] = Mission[k] or {} end luaScuttleBlackout() end
	if t == 130 then P.kill("AkigumoII"); P.kill("MakigumoII") end
	if t == 260 then P.stop() end
end
