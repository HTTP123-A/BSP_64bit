-- YAMA: won by bringing the Yamato to the navigation point, sinking both battleship waves and then the nine Essex carriers
-- STUB GAP: the engine's Effect(...) returns a table with the field Pointer, the stub's returns nothing (yamato.lua:1001 reads YamaFireOne.Pointer)
local rows = 0
Effect = function() rows = rows + 1; return { Pointer = rows } end
local function first(list) for _, u in ipairs(list or {}) do if not u.Dead then return P.kill(u) end end end
return function()
	local t = P.t()
	if P.is("primary", 1) == "open" and Mission.MissionPhase == 1 then
		if not Mission.YAsails then Mission.YAsails = true; NavigatorMoveToPos(Mission.Yamato, Mission.YamatoGoTo) end    -- the player's own helm order
		if math.mod(t, 10) == 0 then first(Mission.AttackWave) end          -- flak and the Zeros of the airfield
	elseif Mission.MissionPhase == 2 and math.mod(t, 15) == 0 then            -- guns of the Yamato, from the reinforcement on also of the Musashi group
		if P.is("primary", 2) == "open" then if not first(Mission.WaveOneTotal) then first(Mission.BruhMoment) end end
	elseif P.is("primary", 3) == "open" and math.mod(t, 15) == 0 then first(Mission.USCarria) end
	P.last(function()
		P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
		for i = 1, 3 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is completed") end
	end)
end
