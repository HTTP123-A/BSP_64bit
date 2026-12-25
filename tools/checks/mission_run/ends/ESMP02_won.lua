-- ESMP02: won by knocking out Midway's guns and airfields in time, beating off the raid and sinking Enterprise, Hornet and Yorktown
-- The player: the first wave (28 bombers, 9 Zeros) destroys the AA and coastal guns, then the three airfields (in this order: the bombers are sent home as soon as the
-- airfields are gone); fighters and the fleet's AA shoot down the Midway wave and the carriers' wave; the carriers' bombers sink the three US carriers.
-- Stub gaps bridged: no guns and no bombs (P.kill is the player's hit), one target every 5 s from 55 s after the clock starts (4.5 km of flight); the clock is 300 s.
local start, n3
P.last(function()
	P.check(P.ends() == "won", "ends: " .. P.ends())
	for n = 1, 4 do P.check(P.is("primary", n) == "completed", "primary " .. n .. " " .. tostring(P.is("primary", n))) end
	P.check(P.is("hidden", 2) == "completed", "no carrier lost: hidden 2 " .. tostring(P.is("hidden", 2)))
end)
local function one(list) for _, u in pairs(list or {}) do if not u.Dead then P.kill(u) return true end end return false end
return function()
	local t = P.t()
	if math.mod(t, 5) ~= 0 or P.ended() then return end
	if P.is("primary", 1) == "open" then
		start = start or t
		if t >= start + 55 and not one(Mission.CoastalGuns) then one(Mission.Airfields) end
	elseif P.is("primary", 3) == "open" then one(Mission.MidwayWave)
	elseif P.is("primary", 4) == "open" then
		if one(Mission.CVWave) or not Mission.YorktownSpawned then return end
		n3 = n3 or t
		if t >= n3 + 60 then one(Mission.USCarriers) end
	end
end
