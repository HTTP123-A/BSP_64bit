-- JM02: won by finding the Nells, shooting down the Buffalos, finding Force Z and sinking Prince of Wales and Repulse
-- The player: the Bettys fly to the Nells (the script orders it), the gunners shoot down six fighter squadrons, the bombers find Force Z, sink the four destroyers and
-- both battleships. When Prince of Wales is in sight already before the script listens for her (AddListener after the film, line 1269), the bombers have to fly out of
-- sight and come back: only a change of the recon level calls the listener, here as in the engine.
-- Stub gaps bridged: no guns and no bombs (P.kill is the player's hit); a squadron flies only with an order: PilotMoveTo is the player's order on the map.
local seen, lost
P.last(function()
	P.check(P.ends() == "won", "ends: " .. P.ends())
	for n = 1, 4 do P.check(P.is("primary", n) == "completed", "primary " .. n .. " " .. tostring(P.is("primary", n))) end
end)
local function fly(to) for _, u in ipairs(Mission.Bombers) do if not u.Dead then PilotMoveTo(u, to) end end end
return function()
	local t = P.t()
	if math.mod(t, 5) ~= 0 or P.ended() then return end
	if P.is("primary", 2) == "open" then
		for _, u in ipairs(Mission.Fighters) do if not u.Dead then P.kill(u) return end end
	elseif P.is("primary", 3) == "open" then
		if Mission.POW.reconlevel[1] < 2 then lost = true end
		if lost then fly(Mission.POW) else fly({ x = 9000, y = 500, z = -9000 }) end
	elseif P.is("primary", 4) == "open" then
		seen = seen or t
		if t < seen + 5 then return end
		for _, u in ipairs(Mission.DDs) do if not u.Dead then P.kill(u) return end end
		if P.is("hidden", 1) == "open" then return end
		if not Mission.Repulse.Dead then P.kill(Mission.Repulse) else P.kill(Mission.POW) end
	end
end
