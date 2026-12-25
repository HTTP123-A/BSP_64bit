-- USNSY: won by the harbor raid beaten off, the King George V brought into the harbor, the three Japanese groups sunk
local sent, tail
local function first(list) for _, u in ipairs(list or {}) do if not u.Dead then return P.kill(u) end end end
P.last(function()
	P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
	for i = 1, 3 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is " .. tostring(P.is("primary", i))) end
end)
return function()
	local t = P.t()
	if P.ended() then return end
	if P.is("primary", 1) == "open" then
		if math.mod(t, 5) == 0 then first(Mission.JapRaid) end                       -- the harbor's guns, PT boats and the Hermes' fighters
	elseif P.is("primary", 2) == "open" then
		if not sent then sent = true; P.check(true, "King George V sets out " .. math.floor(luaGetDistance(Mission.KGV, Mission.HarborEntrance)) .. " m from the harbor"); NavigatorMoveToPos(Mission.KGV, Mission.HarborEntrance) end   -- the player's own helm order
		if math.mod(t, 20) == 0 then first(Mission.SurfaceShips) end                 -- Ise, Tone, Chikuma: guns of the King George V group
	elseif P.is("primary", 3) == "open" then
		if math.mod(t, 10) == 0 then first(Mission.IJNShips) end                     -- guns of the Hood group, planes of the carriers
	end
end
