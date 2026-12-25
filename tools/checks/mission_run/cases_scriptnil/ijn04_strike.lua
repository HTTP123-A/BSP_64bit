-- IJN04: every squadron of the first strike is gone and one ship is left: a second strike comes, and with the ship sunk the mission goes on to its second phase
local a, b, came
P.last(function() P.check(came and came == 3 and P.is("primary", 1) == "completed", "second strike " .. tostring(came) .. " squadrons, primary 1 " .. tostring(P.is("primary", 1)) .. ", end " .. tostring(P.ended())) end)
return function()
	if P.t() < 60 or not Mission or Mission.MissionPhase ~= 1 then if came and Mission.MissionPhase == 2 then P.stop() end return end
	if not a then a = P.t(); for i, u in ipairs(Mission.PhaseOneTrgs) do if i > 1 then P.kill(u) end end; P.sink(P.alive(1)); return end
	if not came and table.getn(P.alive(1)) > 0 then came = table.getn(P.alive(1)); b = P.t() end
	if came and P.t() > b + 20 then P.kill(Mission.PhaseOneTrgs[1]) end
	if P.t() > a + 300 then P.stop() end
end
