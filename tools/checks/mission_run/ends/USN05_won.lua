-- USN05: won by three air raids on Midway shot down, Akagi, Kaga and Soryu sunk, then the Hiryu
local hit
local function first(list) for _, u in ipairs(list or {}) do if not u.Dead then return P.kill(u) end end end
P.last(function()
	P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
	for i = 1, 3 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is " .. tostring(P.is("primary", i))) end
end)
return function()
	local t = P.t()
	if P.ended() then return end
	if P.is("primary", 1) == "open" then
		if math.mod(t, 5) == 0 then first(Mission.PhOnePlanes) end                   -- fighters and flak of Midway
	elseif P.is("primary", 2) == "open" then
		if math.mod(t, 30) == 0 then first(Mission.Ph2Trgs) end                      -- dive bombers of the three American carriers
	elseif Mission.MissionPhase == 3 and not hit and IsListenerActive("hit", "YKHit") then
		-- STUB GAP: planes do not drop anything in the stub. The script sends six squadrons at the Yorktown, three of them invincible: one bomb hits once a squadron is there
		for _, u in ipairs(Mission.YKAttackers) do
			if not hit and not u.Dead and luaGetDistance(u, Mission.Yorktown) < 1500 then hit = true; P.check(true, "squadron " .. math.floor(luaGetDistance(u, Mission.Yorktown)) .. " m from the Yorktown"); P.damage(Mission.Yorktown, 0.8) end
		end
	elseif P.is("primary", 3) == "open" then
		if math.mod(t, 30) == 0 then P.kill(Mission.Hiryu) end                       -- planes of the Enterprise and the Hornet
	end
end
