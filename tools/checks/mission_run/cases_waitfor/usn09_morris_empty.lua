-- USN09: the destroyer that is to scuttle the Hornet has no torpedo left: the last battle begins all the same
local at
P.last(function() P.check(P.is("primary", 2) == "open" and P.is("primary", 3) == "open", "primary 2 " .. tostring(P.is("primary", 2)) .. ", primary 3 " .. tostring(P.is("primary", 3))) end)
return function()
	local t = P.t()
	if Mission.MissionPhase == 1 then
		if t > 30 and not Mission.zz then P.put(Mission.ScoutBomba, -14526, 17000) end
		if IsListenerActive("hit", "ZuihoHit") then Mission.zz = 1; P.damage("Zuiho", 0.8) end
		if IsListenerActive("hit", "HornetHit") then P.damage("Hornet", 0.5) end
		if Mission.CheckPh1Time then P.sink(Mission.BigEAttackers) end
	end
	if not at and IsListenerActive("hit", "HornetSunk") then at = t; if "empty" == "empty" then P.empty(Mission.Morris) else P.kill(Mission.Morris) end end
	if at and t == at + 150 then P.stop() end
end
