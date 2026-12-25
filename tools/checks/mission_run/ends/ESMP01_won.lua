-- ESMP01: won by sinking the Neosho, saving the Shoho from the US bombers, finding the Lexington and sinking her
-- The player: dive bombers sink Sims and Neosho; Shoho's guns and fighters shoot down the six US squadrons; then a scout squadron of the Shokaku finds
-- the Lexington, the carriers' bombers sink five escorts, cripple the Yorktown (she retires below 45%) and sink the Lexington.
-- Stub gaps bridged: no guns and no bombs (P.kill / P.damage is the player's hit); a squadron flies only with an order, so the scout gets PilotMoveTo, the player's order on the map.
local scout, found, sank = nil, nil, 0
P.last(function()
	P.check(P.ends() == "won", "ends: " .. P.ends())
	for n = 1, 4 do P.check(P.is("primary", n) == "completed", "primary " .. n .. " " .. tostring(P.is("primary", n))) end
end)
return function()
	local t = P.t()
	if math.mod(t, 5) ~= 0 or P.ended() then return end
	if P.is("primary", 1) == "open" and t >= 90 then
		if not Mission.Sims.Dead then P.kill(Mission.Sims) else P.kill(Mission.Neosho) end
	elseif P.is("primary", 3) == "never" then
		for _, u in ipairs(Mission.ShohoAttackers or {}) do if not u.Dead then P.kill(u) return end end
	elseif P.is("primary", 3) == "open" then
		if not scout or scout.Dead then
			local i = LaunchSquadron(Mission.Shokaku, 158, 3)
			local id = i and GetProperty(Mission.Shokaku, "slots")[i].squadron
			scout = id and thisTable[tostring(id)]
		else PilotMoveTo(scout, Mission.Lexington) end
	elseif P.is("primary", 4) == "open" then
		found = found or t
		if t < found + 20 then return end
		if sank < 5 then
			for _, u in ipairs(Mission.AlliedCarrierEscorts) do if not u.Dead and u ~= Mission.Lexington and u ~= Mission.Yorktown then P.kill(u); sank = sank + 1 return end end
		elseif P.is("secondary", 1) == "open" then P.damage(Mission.Yorktown, 0.4)
		else P.kill(Mission.Lexington) end
	end
end
