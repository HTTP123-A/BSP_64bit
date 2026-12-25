-- JM06: won by the submarine: the cargo ships sunk, the radio message sent on the surface, a torpedo into the Hornet, then the Yamato sinks her and her escorts
-- STUB GAP: every hit of the stub is told to the script as "HEAVYARTILLERY"; the player has only torpedoes against the Hornet, so the hit on her is one here
local hit = luaJM6CVHitByPlayer
luaJM6CVHitByPlayer = function(target, device, attacker, _, ...) return hit(target, device, attacker, "TORPEDO", unpack(arg)) end
local function first(list) for _, u in ipairs(list or {}) do if u and not u.Dead then return P.kill(u) end end end
return function()
	local t, ph, sub = P.t(), Mission.MissionPhase, Mission.PlayerUnit
	if ph == 1 then
		if not Mission.FleetSpotted then NavigatorMoveToRange(sub, Mission.Cargos[1])                                    -- the player goes for the convoy
		elseif P.is("primary", 1) == "open" and math.mod(t, 30) == 0 then first(Mission.CargoTargets) end               -- one salvo every 30 s
	elseif ph == 2 then
		if Mission.AmbushMovieDone and P.is("secondary", 2) == "open" and math.mod(t, 40) == 0 then P.kill(Mission.Catalina2) end   -- deck gun
		if P.is("primary", 3) == "open" then SetSubmarineDepthLevel(sub, 0) end                                        -- surfaced for the 24 s of the message
	elseif ph == 3 and P.is("primary", 2) == "open" then
		SetSubmarineDepthLevel(sub, 1)
		if luaGetDistance(sub, Mission.Lex) > 1500 then NavigatorMoveToRange(sub, Mission.Lex) elseif not Mission.CVHitByPlayer then P.damage(Mission.Lex, 0.7) end
	elseif ph == 4 and P.is("primary", 4) == "open" and Mission.YamatoMovieDone and math.mod(t, 15) == 0 then
		if not first(Mission.Escorts) and not IsInvincible(Mission.Lex) then P.kill(Mission.Lex) end                    -- guns of the Yamato
	end
	P.last(function()
		P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
		for i = 1, 4 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is completed") end
	end)
end
