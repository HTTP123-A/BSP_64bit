-- JM05: won by taking the radar station, the airfield and the port headquarters and sinking the Lexington with both own carriers afloat
-- STUB GAPS: 1. every ship of the stub has 1000 HP, so the 5000 HP the script takes from the Lexington at the start (jm05.lua:1187) sink her there. She has 8000 HP
-- (vehicleclasses.lua, class 1) and starts damaged: her hull is set before that blow. 2. In the game an airfield changes sides with its command building, in the stub each by itself: both are taken here
local blow = AddDamage
AddDamage = function(u, v) if P.t() == 0 and Mission.Lexington and u == Mission.Lexington then OverrideHP(u, 8000) end return blow(u, v) end
return function()
	local t = P.t()
	if t == 180 then P.kill(Mission.Lexington) end                             -- Kates and Vals of the Shokaku and the Zuikaku
	if t == 200 then P.kill(Mission.Yorktown) end                              -- secondary 2, before she is away
	if t == 300 then P.capture(Mission.RadarStation, 1) end                    -- the landing ships of the player: radar station, airfield, port
	if t == 420 then P.capture("SecondaryCommandBuilding 01", 1); P.capture(Mission.Airfields[2], 1) end
	if t == 600 then P.capture("MainCommandBuilding 01", 1); P.capture(Mission.Airfields[1], 1) end
	P.last(function()
		P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
		P.check(Mission.Lexington.KillReason == "enemy", "the Lexington was sunk by the player: " .. tostring(Mission.Lexington.KillReason))
		for i = 1, 5 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is completed") end
	end)
end
