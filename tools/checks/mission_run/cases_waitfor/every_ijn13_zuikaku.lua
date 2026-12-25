-- EVERY IJN13: the Zuikaku is sunk in the first phase: the next phases still begin
local sunk
P.last(function() P.check(P.is("primary", 3) == "open", "phase " .. tostring(Mission.MissionPhase) .. ", primary 3 " .. tostring(P.is("primary", 3))) end)
return function()
	local t = P.t()
	if not sunk and P.is("primary", 1) == "open" then sunk = t; P.kill("Zuikaku") end
	if sunk and t > sunk + 20 and P.is("primary", 1) == "open" then for _, u in pairs(P.goals("primary")) do if type(u) == "table" and u.ID and u.Party == 0 then P.kill(u) end end end
	if sunk and t == sunk + 150 then P.stop() end
end
