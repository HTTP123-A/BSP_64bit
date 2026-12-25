-- USNBR: own destroyers are sunk: the big ships of the enemy still choose living targets
return function()
	local t = P.t()
	if P.is("primary",1) == "open" and not Mission.a then Mission.a = t end
	if Mission.a and t == Mission.a + 20 then
		for i = 6, 13 do P.kill(Mission.USNShips[i]) end
		Mission.shots = 0; local old = SetFireTarget
		SetFireTarget = function(u, x) if x and not x.Dead then Mission.shots = Mission.shots + 1 end return old(u, x) end
	end
	if Mission.a and t == Mission.a + 40 then P.check(P.ends() == "" and Mission.shots > 0, "targets chosen after the loss: " .. Mission.shots); P.stop() end
end
