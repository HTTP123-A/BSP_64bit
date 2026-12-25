-- IJN24: won by the transports kept alive, the three destroyers left afloat
-- IJN24: phase 3: hidden objective "Sink the 3 destroyers sent after your transports!", FREE = leave them afloat
rawset(_G, "AddDamage", function() end)
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; P.sink(Mission.InitAttackers) end
	if s == 1 and Mission.MissionPhase == 2 and P.is("primary", 2) == "open" then s = 2; local p = GetPosition(Mission.CruzaGoTo); for _, u in pairs(Mission.JapCruzas) do P.put(u, p.x, p.z) end end
	if s == 2 and P.is("hidden", 1) == "open" then s = 3; at = P.t(); end
	if s == 3 and P.t() == at + 30 then s = 4; P.sink(Mission.USTroops) end
	if s == 4 and P.ended() then s = 5; P.check(P.is("hidden", 1) ~= "completed", "destroyers afloat " .. table.getn(luaRemoveDeadsFromTable(Mission.MaruAttackas)) .. ", hidden1 " .. P.is("hidden", 1)) end
end
