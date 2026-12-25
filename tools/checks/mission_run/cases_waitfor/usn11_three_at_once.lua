-- USN11: the submarine sinks the three transports unseen, each with its first torpedo: the hunt for her begins
local at
return function()
	local t = P.t()
	if not at and Mission.MissionPhase == 1 and P.is("primary", 1) == "open" and t > 40 then at = t; P.sink(Mission.Convoy) end
	if at and t == at + 60 then P.check(Mission.MissionPhase >= 2 and Mission.ReconPlane and true or false, "phase " .. Mission.MissionPhase .. ", scout plane " .. tostring(Mission.ReconPlane)); P.stop() end
end
