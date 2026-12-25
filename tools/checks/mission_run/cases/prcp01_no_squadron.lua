-- PRCP01: no squadron of the Enterprise is in the air when phase 3 begins: the Junyo sunk still has to bring phase 4
local s = 0
ForceSelectUnit = function() end
P.last(function() P.check(Mission.MissionPhase == 4, "Junyo sunk, phase " .. tostring(Mission.MissionPhase) .. ", ended " .. tostring(P.ended())) end)
return function()
	local t = P.t()
	if Mission.MissionPhase == 2 or Mission.MissionPhase == 666 then P.sink(luaGetOwnUnits("plane", PARTY_JAPANESE)) end
	if Mission.Junyo and not Mission.Junyo.Dead and Mission.MissionPhase ~= 3 then for _, u in ipairs(luaGetOwnUnits("plane", PARTY_ALLIED)) do if u ~= Mission.Kingfisher then P.kill(u) end end end
	if s == 0 and Mission.MissionPhase == 3 then s = 1; at = t end
	if s == 1 and t > at + 40 then s = 2; at = t; P.kill(Mission.Junyo) end
	if s == 2 and t > at + 60 then s = 3; P.stop() end
end
