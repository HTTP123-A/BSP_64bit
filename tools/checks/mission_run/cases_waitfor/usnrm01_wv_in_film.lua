-- USNRM01: the torpedo planes of the opening film sink the West Virginia: the raid goes on to its next films all the same
local at
return function()
	local t = P.t()
	if not at and Mission.TorpTable and not IsListenerActive("kill", "Listener_WVDead") then at = t + 20 end
	if at and t == at then P.kill("West Virginia") end
	if at and t == at + 400 then P.check(Mission.MissionPhase >= 2, "phase " .. Mission.MissionPhase); P.stop() end
end
