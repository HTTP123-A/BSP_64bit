-- USN11: won by hiding the submarine, sinking the convoy and Hiei with the Enterprise's group, then the whole Japanese force of the night battle
-- The player: the Narwhal torpedoes two of the first three transports, is seen, and dives below 70 m; then planes and PT boats sink the other transports before one
-- reaches a landing point, Hiei and Kinugasa are sunk before they reach the Enterprise; at last South Dakota's group sinks every ship of the night battle.
-- Stub gaps bridged: 1. no guns, bombs or torpedoes: P.kill / P.damage is the player's hit. 2. the stub does not take a submarine down when she is ordered to dive:
-- PutTo gives her the depth of the deepest level. 3. HieiSmoke (line 2507): ExplodeToParts sinks a ship at once in the stub, in the engine it takes parts off; and every
-- ship of the stub has 1000 HP, so its AddDamage 2000 would sink her too: she gets the 9000 HP of her class. 4. all ships of the stub sail six times as fast as in the
-- game while films and dialogues run in real time: the transports get a sixth of their speed, which is their real speed.
local deep, hiei, slowed = nil, nil, {}
ExplodeToParts = function(u) OverrideHP(u, 9000) end
P.last(function()
	P.check(P.ends() == "won", "ends: " .. P.ends())
	for n = 1, 5 do P.check(P.is("primary", n) == "completed", "primary " .. n .. " " .. tostring(P.is("primary", n))) end
end)
local function first(list) for _, u in ipairs(list) do if not u.Dead then P.kill(u) return true end end return false end
local function transports(most)
	local n = 0
	for _, u in ipairs(Mission.Convoy) do if not u.Dead and u.State == 0 then n = n + 1 end end
	if n <= most then return false end
	for _, u in ipairs(Mission.Convoy) do if not u.Dead and u.State == 0 then P.kill(u) return true end end
end
return function()
	local t = P.t()
	for _, u in ipairs(Mission.Convoy or {}) do if not u.Dead and not slowed[u.ID] then slowed[u.ID] = true; SetShipMaxSpeed(u, Mission.SpeedOfConvoy / 6) end end
	if math.mod(t, 5) ~= 0 or P.ended() then return end
	local phase = Mission.MissionPhase
	if phase == 1 and t >= 60 then
		if not transports(1) then P.damage(Mission.Convoy[1], 0.6) end
	elseif phase == 2 and P.is("primary", 3) == "open" then
		deep = deep or t
		if t >= deep + 20 then local p = GetPosition(Mission.USN_Sub[1]); PutTo(Mission.USN_Sub[1], { x = p.x, y = -80, z = p.z }) end
	elseif phase == 3 then
		if P.is("primary", 5) ~= "open" then return end
		if transports(0) then return end
		if P.is("primary", 4) == "open" then hiei = hiei or t; if t >= hiei + 20 then if not Mission.Kinugasa.Dead then P.kill(Mission.Kinugasa) else P.kill(Mission.Hiei) end end end
	elseif phase == 4 and P.is("primary", 2) == "open" then first(Mission.JAP_Units) end
end
