-- IJN22: won by win by reaching the nav point with the incoming enemy ships afloat; Effect answers a table as in the game
rawset(_G, "Effect", function() return {Pointer = 1} end)
local s = 0
return function()
	if s == 0 and Mission.PhOneAttackers and P.t() % 20 == 0 and Mission.MissionPhase == 1 then P.sink(Mission.PhOneAttackers) end
	if s == 0 and P.is("primary", 2) == "open" and P.is("secondary", 1) == "open" then s = 1; at = P.t() end
	if s == 1 and P.t() == at + 60 then P.put(Mission.Zuiryu, 3000, 6500) end
	if s == 1 and P.ended() then s = 2; local n = table.getn(luaRemoveDeadsFromTable(Mission.SecObjTrg)); P.check(not (n > 0 and P.is("secondary", 1) == "completed"), "incoming ships afloat " .. n .. ", secondary1 " .. P.is("secondary", 1) .. ", blockade afloat " .. table.getn(luaRemoveDeadsFromTable(Mission.Blockade)) .. ", primary3 " .. P.is("primary", 3)) end
end
