-- USN06: the eight squadrons dropped their bombs and the airfield still stands: the carriers of the player get bombers and are his; with them the phase can be won
local give, stock, his, at = AddAirBaseStock, 0, 0, nil
AddAirBaseStock = function(u, class, n) if class == 108 then stock = stock + n end return give(u, class, n) end
local role = SetRoleAvailable
SetRoleAvailable = function(u, r, p) if at and Mission.MissionPhase == 1 and (u == Mission.USCarria[1] or u == Mission.USCarria[2]) and p == PLAYER_ANY then his = his + 1 end return role(u, r, p) end
return function()
	local t = P.t()
	if not at and P.is("primary", 1) == "open" then
		at = t
		for _, u in pairs(Mission.IntroTrgs) do if u ~= Mission.HendersonField then P.kill(u) end end
		for i = 1, 8 do P.empty("SBD" .. i) end
	end
	if at and t == at + 90 then
		P.check(stock == 80 and his == 2 and Mission.MissionPhase == 1, "bombers on the carriers " .. stock .. ", carriers of the player " .. his)
		P.kill(Mission.HendersonField)
	end
	if at and t == at + 130 then P.check(Mission.MissionPhase == 2 and P.is("primary", 2) == "open", "phase " .. tostring(Mission.MissionPhase)); P.stop() end
end
